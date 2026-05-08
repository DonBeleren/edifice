/* SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0 */
/*
Edifice DSL: parser.y

  Builds an AST (Ast.h) from the source. Execution is performed afterwards by
  edifice::Interpreter walking the tree. Bison actions only allocate nodes;
  no Building::* calls happen during parse.
*/

%defines "parser.h"

/* Token prefix avoids the half-dozen Windows macros that collide with our
   token names (INT, FLOAT, IN, NOT, AND, OR are all #define'd by windef.h /
   winnt.h). With api.token.prefix={TOK_}, references in actions and the
   lexer must use TOK_INT, TOK_FLOAT, etc. */
%define api.token.prefix {TOK_}

/* %code requires goes into parser.h, ahead of the YYSTYPE union definition.
   The union references edifice::* and std::vector<ExprPtr>, so these types
   must be visible everywhere parser.h is included (lexer.l, GLWidget3D.cpp,
   etc.), not just in parser.cpp. */
%code requires {
	#include <memory>
	#include <vector>
	#include <string>
	#include "Ast.h"
}

/* %code goes into parser.cpp AFTER #include "parser.h", so by the time
   `using namespace edifice;` runs, the namespace is actually declared
   (parser.h pulled in Ast.h via the %code requires block above). The old
   %{ %} prologue runs BEFORE the parser.h include, which made the using
   directive a no-op. */
%code {
	#include <cstdio>
	#include <cstdlib>
	#include <iostream>

	using namespace edifice;

	extern int yylex();
	extern int yylineno;
	extern void yyerror(const char* s);

	// Parser output: populated by the top-level production. MainWindow reads
	// this after yyparse() returns, then runs Interpreter on it.
	std::unique_ptr<BlockStmt> g_program;

	// Helper templates: take a raw pointer (newly heap-allocated by the
	// action), set its line number from yylineno, and wrap in a unique_ptr
	// for transfer to a parent node via the YYSTYPE pointer fields.
	template<typename T> static T* newNode() { T* p = new T(); p->line = yylineno; return p; }
}

%union {
	int          ival;
	double       dval;
	char*        sval;          /* malloc'd C-string from lexer */
	edifice::Stmt*      stmt;
	edifice::Expr*      expr;
	edifice::BlockStmt* block;
	edifice::CallExpr*  call;
	std::vector<edifice::ExprPtr>* exprList;
	std::vector<edifice::StmtPtr>* stmtList;
	std::vector<std::string>*      strList;   /* fn parameter names */
}

%token <ival> INT
%token <dval> FLOAT
%token <sval> IDENT
%token <sval> STRING_LITERAL

%token LET FOR IN IF ELSE FN RULE SPLIT
%token LBRACE RBRACE LBRACKET RBRACKET LPAREN RPAREN
%token COMMA DOT ASSIGN
%token RANGE
%token PLUS MINUS STAR SLASH PERCENT
%token LT GT LE GE EQ NE
%token AND OR NOT

%type <stmt>     stmt let_stmt assign_stmt tuple_assign_stmt for_stmt if_stmt call_stmt fn_stmt
%type <stmt>     rule_stmt split_stmt
%type <stmt>     else_part
%type <block>    block program
%type <stmtList> stmt_list
%type <expr>     expr primary unary
%type <expr>     range_expr or_expr and_expr cmp_expr add_expr mul_expr
%type <call>     call_expr
%type <exprList> arg_list arg_list_opt tuple_lhs
%type <strList>  param_list param_list_opt

%start program

%%

program
	: stmt_list  {
		auto* b = newNode<BlockStmt>();
		b->stmts = std::move(*$1);
		delete $1;
		g_program.reset(b);
		$$ = b;
	}
	;

stmt_list
	: /* empty */         { $$ = new std::vector<StmtPtr>(); }
	| stmt_list stmt      { $1->emplace_back($2); $$ = $1; }
	;

stmt
	: let_stmt            { $$ = $1; }
	| tuple_assign_stmt   { $$ = $1; }
	| assign_stmt         { $$ = $1; }
	| for_stmt            { $$ = $1; }
	| if_stmt             { $$ = $1; }
	| fn_stmt             { $$ = $1; }
	| rule_stmt           { $$ = $1; }
	| split_stmt          { $$ = $1; }
	| call_stmt           { $$ = $1; }
	| block               { $$ = $1; }
	;

let_stmt
	: LET IDENT ASSIGN expr {
		auto* n = newNode<LetStmt>();
		n->name = $2; free($2);
		n->value.reset($4);
		$$ = n;
	}
	;

assign_stmt
	: IDENT ASSIGN expr {
		auto* n = newNode<AssignStmt>();
		n->name = $1; free($1);
		n->value.reset($3);
		$$ = n;
	}
	;

tuple_assign_stmt
	: LPAREN tuple_lhs RPAREN ASSIGN call_expr {
		auto* n = newNode<TupleAssignStmt>();
		n->names = std::move(*$2);
		delete $2;
		n->call.reset($5);
		$$ = n;
	}
	;

tuple_lhs
	: expr                  { auto* v = new std::vector<ExprPtr>(); v->emplace_back($1); $$ = v; }
	| tuple_lhs COMMA expr  { $1->emplace_back($3); $$ = $1; }
	;

call_stmt
	: call_expr {
		auto* n = newNode<CallStmt>();
		n->call.reset($1);
		$$ = n;
	}
	;

call_expr
	: IDENT LPAREN arg_list_opt RPAREN {
		auto* c = newNode<CallExpr>();
		c->callee = $1; free($1);
		c->args = std::move(*$3);
		delete $3;
		$$ = c;
	}
	| IDENT DOT IDENT LPAREN arg_list_opt RPAREN {
		auto* c = newNode<CallExpr>();
		c->receiver = $1; free($1);
		c->callee   = $3; free($3);
		c->args = std::move(*$5);
		delete $5;
		$$ = c;
	}
	;

arg_list_opt
	: /* empty */         { $$ = new std::vector<ExprPtr>(); }
	| arg_list            { $$ = $1; }
	;

arg_list
	: expr                { auto* v = new std::vector<ExprPtr>(); v->emplace_back($1); $$ = v; }
	| arg_list COMMA expr { $1->emplace_back($3); $$ = $1; }
	;

for_stmt
	: FOR IDENT IN expr block {
		auto* n = newNode<ForStmt>();
		n->var = $2; free($2);
		n->iterable.reset($4);
		n->body.reset($5);
		$$ = n;
	}
	;

if_stmt
	: IF expr block else_part {
		auto* n = newNode<IfStmt>();
		n->cond.reset($2);
		n->thenBlk.reset($3);
		n->elseStmt.reset($4);
		$$ = n;
	}
	;

fn_stmt
	: FN IDENT LPAREN param_list_opt RPAREN block {
		auto* n = newNode<FnDefStmt>();
		n->name = $2; free($2);
		n->params = std::move(*$4);
		delete $4;
		n->body.reset($6);
		$$ = n;
	}
	;

rule_stmt
	: RULE IDENT block {
		auto* n = newNode<RuleDefStmt>();
		n->name = $2; free($2);
		n->body.reset($3);
		$$ = n;
	}
	| RULE IDENT LPAREN param_list_opt RPAREN block {
		auto* n = newNode<RuleDefStmt>();
		n->name = $2; free($2);
		n->params = std::move(*$4); delete $4;
		n->body.reset($6);
		$$ = n;
	}
	;

/* split(axis, pcts) { ChildRule* }   or  { ChildRule*(idx) }
   The body uses a custom production rather than 'block' to avoid
   parsing `Foo*` as a normal stmt (where * would be the multiply op). */
split_stmt
	: SPLIT LPAREN expr COMMA expr RPAREN LBRACE IDENT STAR RBRACE {
		auto* n = newNode<SplitStmt>();
		n->axis.reset($3);
		n->pcts.reset($5);
		n->childRule = $8; free($8);
		n->passIndex = false;
		$$ = n;
	}
	| SPLIT LPAREN expr COMMA expr RPAREN LBRACE IDENT STAR LPAREN IDENT RPAREN RBRACE {
		auto* n = newNode<SplitStmt>();
		n->axis.reset($3);
		n->pcts.reset($5);
		n->childRule = $8; free($8);
		n->passIndex = true;
		/* Inner IDENT is purely a placeholder (e.g. "idx"). The interpreter
		   binds the iteration index to the rule's first declared param
		   regardless of what name is written here. */
		free($11);
		$$ = n;
	}
	;

param_list_opt
	: /* empty */         { $$ = new std::vector<std::string>(); }
	| param_list          { $$ = $1; }
	;

param_list
	: IDENT                  { auto* v = new std::vector<std::string>(); v->emplace_back($1); free($1); $$ = v; }
	| param_list COMMA IDENT { $1->emplace_back($3); free($3); $$ = $1; }
	;

else_part
	: /* empty */         { $$ = nullptr; }
	| ELSE block          { $$ = static_cast<Stmt*>($2); }
	| ELSE if_stmt        { $$ = $2; }
	;

block
	: LBRACE stmt_list RBRACE {
		auto* b = newNode<BlockStmt>();
		b->stmts = std::move(*$2);
		delete $2;
		$$ = b;
	}
	;

/* Expressions, lowest to highest precedence. */
expr
	: or_expr             { $$ = $1; }
	;

or_expr
	: and_expr                   { $$ = $1; }
	| or_expr OR and_expr        {
		auto* b = newNode<BinaryExpr>(); b->op = "||";
		b->lhs.reset($1); b->rhs.reset($3); $$ = b;
	}
	;

and_expr
	: cmp_expr                   { $$ = $1; }
	| and_expr AND cmp_expr      {
		auto* b = newNode<BinaryExpr>(); b->op = "&&";
		b->lhs.reset($1); b->rhs.reset($3); $$ = b;
	}
	;

cmp_expr
	: range_expr                 { $$ = $1; }
	| cmp_expr LT range_expr     { auto* b = newNode<BinaryExpr>(); b->op = "<";  b->lhs.reset($1); b->rhs.reset($3); $$ = b; }
	| cmp_expr GT range_expr     { auto* b = newNode<BinaryExpr>(); b->op = ">";  b->lhs.reset($1); b->rhs.reset($3); $$ = b; }
	| cmp_expr LE range_expr     { auto* b = newNode<BinaryExpr>(); b->op = "<="; b->lhs.reset($1); b->rhs.reset($3); $$ = b; }
	| cmp_expr GE range_expr     { auto* b = newNode<BinaryExpr>(); b->op = ">="; b->lhs.reset($1); b->rhs.reset($3); $$ = b; }
	| cmp_expr EQ range_expr     { auto* b = newNode<BinaryExpr>(); b->op = "=="; b->lhs.reset($1); b->rhs.reset($3); $$ = b; }
	| cmp_expr NE range_expr     { auto* b = newNode<BinaryExpr>(); b->op = "!="; b->lhs.reset($1); b->rhs.reset($3); $$ = b; }
	;

range_expr
	: add_expr                   { $$ = $1; }
	| add_expr RANGE add_expr    {
		auto* r = newNode<RangeExpr>();
		r->lo.reset($1); r->hi.reset($3); $$ = r;
	}
	;

add_expr
	: mul_expr                   { $$ = $1; }
	| add_expr PLUS  mul_expr    { auto* b = newNode<BinaryExpr>(); b->op = "+"; b->lhs.reset($1); b->rhs.reset($3); $$ = b; }
	| add_expr MINUS mul_expr    { auto* b = newNode<BinaryExpr>(); b->op = "-"; b->lhs.reset($1); b->rhs.reset($3); $$ = b; }
	;

mul_expr
	: unary                      { $$ = $1; }
	| mul_expr STAR    unary     { auto* b = newNode<BinaryExpr>(); b->op = "*"; b->lhs.reset($1); b->rhs.reset($3); $$ = b; }
	| mul_expr SLASH   unary     { auto* b = newNode<BinaryExpr>(); b->op = "/"; b->lhs.reset($1); b->rhs.reset($3); $$ = b; }
	| mul_expr PERCENT unary     { auto* b = newNode<BinaryExpr>(); b->op = "%"; b->lhs.reset($1); b->rhs.reset($3); $$ = b; }
	;

unary
	: primary                    { $$ = $1; }
	| MINUS unary                { auto* u = newNode<UnaryExpr>(); u->op = "-"; u->rhs.reset($2); $$ = u; }
	| NOT unary                  { auto* u = newNode<UnaryExpr>(); u->op = "!"; u->rhs.reset($2); $$ = u; }
	;

primary
	: INT                        { auto* n = newNode<NumLit>(); n->value = Value::makeInt($1);   $$ = n; }
	| FLOAT                      { auto* n = newNode<NumLit>(); n->value = Value::makeDouble($1); $$ = n; }
	| STRING_LITERAL             { auto* n = newNode<StrLit>(); n->value = $1; free($1); $$ = n; }
	| IDENT                      { auto* n = newNode<IdentRef>(); n->name = $1; free($1); $$ = n; }
	| LBRACKET arg_list_opt RBRACKET {
		auto* a = newNode<ArrayLit>();
		a->elems = std::move(*$2);
		delete $2;
		$$ = a;
	}
	| primary LBRACKET expr RBRACKET {
		auto* x = newNode<IndexExpr>();
		x->container.reset($1);
		x->index.reset($3);
		$$ = x;
	}
	| call_expr                  { $$ = $1; }
	| LPAREN expr RPAREN         { $$ = $2; }
	;

%%

/* yyerror is defined in src/WallMesh.cpp (legacy location). Don't duplicate. */
