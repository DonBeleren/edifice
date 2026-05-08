/* SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0 */
/*
Edifice DSL: lexer.l

  Section 1: %top + options
  %%
  Section 2: token rules
  %%
  Section 3: C code
*/

%option noyywrap
%option yylineno

%top{
	#include <cstdio>
	#include <cstdlib>
	#include <cstring>
	#include <iostream>
	#include <string>
	#include "parser.h"
}

%x SLINE_COMMENT
%x BLOCK_COMMENT
%x STR

%{
	static std::string s_strBuf;
%}

%%

	/* whitespace + comments */
[ \t\r\n]+				;
"//"					{ BEGIN(SLINE_COMMENT); }
<SLINE_COMMENT>\n		{ BEGIN(INITIAL); }
<SLINE_COMMENT>.		;
"/*"					{ BEGIN(BLOCK_COMMENT); }
<BLOCK_COMMENT>"*/"		{ BEGIN(INITIAL); }
<BLOCK_COMMENT>\n		;
<BLOCK_COMMENT>.		;

	/* string literals "..." with simple escapes */
\"					{ s_strBuf.clear(); BEGIN(STR); }
<STR>\"				{ BEGIN(INITIAL); yylval.sval = strdup(s_strBuf.c_str()); return TOK_STRING_LITERAL; }
<STR>\\n			{ s_strBuf += '\n'; }
<STR>\\t			{ s_strBuf += '\t'; }
<STR>\\\\			{ s_strBuf += '\\'; }
<STR>\\\"			{ s_strBuf += '"'; }
<STR>\\.			{ s_strBuf += yytext[1]; }
<STR>[^\\\"]+		{ s_strBuf += yytext; }

	/* numeric literals: float must come before int to win on dotted form */
[0-9]+\.[0-9]+		{ yylval.dval = atof(yytext); return TOK_FLOAT; }
[0-9]+				{ yylval.ival = atoi(yytext); return TOK_INT; }

	/* keywords */
"let"				{ return TOK_LET; }
"var"				{ return TOK_LET; }   /* alias */
"for"				{ return TOK_FOR; }
"in"				{ return TOK_IN; }
"if"				{ return TOK_IF; }
"else"				{ return TOK_ELSE; }
"fn"				{ return TOK_FN; }
"rule"				{ return TOK_RULE; }
"split"				{ return TOK_SPLIT; }

	/* multi-char operators (must precede single-char) */
".."				{ return TOK_RANGE; }
"=="				{ return TOK_EQ; }
"!="				{ return TOK_NE; }
"<="				{ return TOK_LE; }
">="				{ return TOK_GE; }
"&&"				{ return TOK_AND; }
"||"				{ return TOK_OR; }

	/* single-char operators / punctuation */
"{"					{ return TOK_LBRACE; }
"}"					{ return TOK_RBRACE; }
"["					{ return TOK_LBRACKET; }
"]"					{ return TOK_RBRACKET; }
"("					{ return TOK_LPAREN; }
")"					{ return TOK_RPAREN; }
","					{ return TOK_COMMA; }
"."					{ return TOK_DOT; }
"="					{ return TOK_ASSIGN; }
"+"					{ return TOK_PLUS; }
"-"					{ return TOK_MINUS; }
"*"					{ return TOK_STAR; }
"/"					{ return TOK_SLASH; }
"%"					{ return TOK_PERCENT; }
"<"					{ return TOK_LT; }
">"					{ return TOK_GT; }
"!"					{ return TOK_NOT; }

	/* identifiers (letters / digits / underscore, must start with letter or _) */
[A-Za-z_][A-Za-z0-9_]*	{ yylval.sval = strdup(yytext); return TOK_IDENT; }

	/* anything else is a lexer error */
.					{ std::cerr << "lexer: unexpected char '" << yytext << "' at line " << yylineno << std::endl; }

%%
