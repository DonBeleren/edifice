// SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
#pragma once

// AST node hierarchy for the Edifice DSL.
//
// Two-phase model: Bison builds a tree of these nodes (no side effects);
// Interpreter walks the tree calling Building::* methods. Nodes own their
// children via unique_ptr; copying is disallowed.

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

namespace edifice {

// ---------- Value -------------------------------------------------------
// Runtime value type produced by expression evaluation. Strings carry both
// identifier names (e.g. "aFf01") and format() output. Arrays are also used
// for numeric tuples like RGB triples ([0.15, 0.15, 0.15]).
struct Value {
	enum class Kind { Null, Int, Double, String, Array };
	Kind kind = Kind::Null;
	int64_t i = 0;
	double  d = 0.0;
	std::string s;
	std::vector<Value> arr;

	static Value makeInt(int64_t v)            { Value x; x.kind = Kind::Int;    x.i = v; return x; }
	static Value makeDouble(double v)          { Value x; x.kind = Kind::Double; x.d = v; return x; }
	static Value makeString(std::string v)     { Value x; x.kind = Kind::String; x.s = std::move(v); return x; }
	static Value makeArray(std::vector<Value> v){ Value x; x.kind = Kind::Array; x.arr = std::move(v); return x; }

	bool isInt()    const { return kind == Kind::Int; }
	bool isDouble() const { return kind == Kind::Double; }
	bool isNumber() const { return kind == Kind::Int || kind == Kind::Double; }
	bool isString() const { return kind == Kind::String; }
	bool isArray()  const { return kind == Kind::Array; }
	bool isTruthy() const;
	double asDouble() const { return kind == Kind::Int ? (double)i : d; }
	int64_t asInt() const   { return kind == Kind::Int ? i : (int64_t)d; }
	const std::string& asString() const { return s; }

	inline std::string toString() const {
		switch (kind) {
			case Kind::Null:   return "null";
			case Kind::Int:    return std::to_string(i);
			case Kind::Double: return std::to_string(d);
			case Kind::String: return s;
			case Kind::Array: {
				std::string out = "[";
				for (size_t k = 0; k < arr.size(); ++k) {
					if (k) out += ", ";
					out += arr[k].toString();
				}
				return out + "]";
			}
		}
		return "";
	}
};

inline bool Value::isTruthy() const {
	switch (kind) {
		case Kind::Null:   return false;
		case Kind::Int:    return i != 0;
		case Kind::Double: return d != 0.0;
		case Kind::String: return !s.empty();
		case Kind::Array:  return !arr.empty();
	}
	return false;
}

// ---------- Forward decls -----------------------------------------------
struct Expr;
struct Stmt;
struct CallExpr;
struct BlockStmt;
using ExprPtr = std::unique_ptr<Expr>;
using StmtPtr = std::unique_ptr<Stmt>;
using CallExprPtr  = std::unique_ptr<CallExpr>;
using BlockStmtPtr = std::unique_ptr<BlockStmt>;

// ---------- Expressions -------------------------------------------------
struct Expr {
	int line = 0;
	virtual ~Expr() = default;
};

struct NumLit  : Expr { Value value; };                            // int or double literal
struct StrLit  : Expr { std::string value; };                      // "..." literal
struct IdentRef: Expr { std::string name; };                       // bare identifier

struct ArrayLit : Expr { std::vector<ExprPtr> elems; };            // [a, b, c]
struct IndexExpr: Expr { ExprPtr container, index; };              // arr[i]
struct UnaryExpr: Expr { std::string op; ExprPtr rhs; };           // -x, !x
struct BinaryExpr: Expr { std::string op; ExprPtr lhs, rhs; };     // a OP b
struct RangeExpr: Expr { ExprPtr lo, hi; };                        // lo..hi (half-open)

struct CallExpr : Expr {
	// callee is the function name (e.g. "format", "surfaceSplit", "obj").
	// receiver is non-empty for method-call syntax: receiver.callee(args).
	// For example "tower.insert(ground)" carries receiver="tower",
	// callee="insert". The interpreter prepends the receiver as the first
	// arg before dispatch.
	std::string receiver;
	std::string callee;
	std::vector<ExprPtr> args;
};

// ---------- Statements --------------------------------------------------
struct Stmt {
	int line = 0;
	virtual ~Stmt() = default;
};

struct LetStmt : Stmt { std::string name; ExprPtr value; };       // let x = e
struct AssignStmt : Stmt { std::string name; ExprPtr value; };    // x = e

// (a, b) = call(...). The call must resolve to a builtin that supports tuple
// output (currently only surfaceSplit). The interpreter evaluates `names` to
// strings and prepends them as the first two args of the underlying call.
struct TupleAssignStmt : Stmt {
	std::vector<ExprPtr> names;
	CallExprPtr call;
};

struct ForStmt : Stmt {
	std::string var;          // loop variable
	ExprPtr iterable;         // a RangeExpr or an array-typed expression
	BlockStmtPtr body;
};

struct IfStmt : Stmt {
	ExprPtr cond;
	BlockStmtPtr thenBlk;
	StmtPtr elseStmt;         // BlockStmt OR another IfStmt; null if no else
};

struct BlockStmt : Stmt {
	std::vector<StmtPtr> stmts;
};

struct CallStmt : Stmt {
	CallExprPtr call;
};

// Top-level user-defined function. Body is executed against a fresh scope
// with `params` bound to the call's evaluated args. The interpreter
// registers FnDefStmt instances in a map and falls through to it when a
// call's callee doesn't match any builtin.
struct FnDefStmt : Stmt {
	std::string name;
	std::vector<std::string> params;
	BlockStmtPtr body;
};

// ---------- Shape grammar nodes -----------------------------------------
// A `rule` is a function that operates on the implicit "current shape"
// stack. Same shape as FnDefStmt at the AST level. The interpreter just
// registers it in a separate rule registry so split{...} bodies can dispatch
// by name. Rule bodies use color() / texture() / faceAxis as builtins that
// read the top-of-stack shape.
struct RuleDefStmt : Stmt {
	std::string name;
	std::vector<std::string> params;   // optional rule params (e.g. (idx))
	BlockStmtPtr body;
};

// `split(axis, pcts) { ChildRule* }` or `{ ChildRule*(idx) }`. Lowered by
// the interpreter to: multiSplit on the current shape, then for each child
// piece push a new shape and call ChildRule with optional index parameter.
struct SplitStmt : Stmt {
	ExprPtr axis;        // expression evaluating to "x"|"y"|"z" string (or "faceAxis")
	ExprPtr pcts;        // expression evaluating to array of doubles
	std::string childRule;
	bool passIndex = false;  // true if the child-rule form was `Foo*(idx)`
};

} // namespace edifice
