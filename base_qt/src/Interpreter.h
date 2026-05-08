// SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
#pragma once

#include "Ast.h"
#include "Building.hpp"      // for BuildingSnapshot

#include <functional>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

namespace edifice {

// Walks an AST built by parser.y and dispatches the leaf operations to the
// supplied Building instance. All control flow (let, for, if, tuple-assign)
// is interpreter-only; Building never sees it.
class Interpreter {
public:
	explicit Interpreter(Building* bldg) : m_bldg(bldg) {}

	// Top-level entry. Pushes the global scope, runs `program`, pops.
	// Returns true on success; false if a runtime error was reported (in
	// which case the script aborted). Takes ownership of the AST so that a
	// subsequent runOrPartial() can diff the new AST against this one.
	bool run(std::unique_ptr<BlockStmt> program);

	// Adapter for callers that just have a raw pointer (legacy / one-shot
	// flows). Internally clones the relevant top-level structure into a
	// freshly-owned BlockStmt. Costs an extra parse-equivalent walk but
	// keeps the main entry point's ownership semantics clean.
	bool run(BlockStmt* programNonOwning);

	// Incremental entry point: compares newProgram's top-level statements
	// against the previously-run AST, restores the Building snapshot taken
	// before the earliest changed statement, and replays the new statements
	// from there forward. Falls back to a full run() if there's no previous
	// AST (first call) or if the change starts at index 0.
	//
	// Returns true on success. After this call the interpreter takes
	// ownership of newProgram and replaces its m_lastProgram with it.
	bool runOrPartial(std::unique_ptr<BlockStmt> newProgram);

	// Returns the top-level statement count of the most recently run AST,
	// or 0 if no run has happened yet. Useful for callers that want to
	// know how much progress a partial replay has to do.
	int lastTopLevelCount() const;

	// Progress reporting. The callback fires periodically during run() with
	// (ops_done, ops_total). Total is computed by walking the AST once before
	// execution starts (see estimateOps); for-loops with constant ranges are
	// counted exactly, for-loops over runtime arrays are skipped (so the
	// total may slightly under-count if the script uses dynamic iterables).
	using ProgressFn = std::function<void(int done, int total)>;
	void setProgressCallback(ProgressFn fn) { m_progress = std::move(fn); }

	// Pure AST walker. Counts the Building::* calls a program will issue.
	// Cheap (microseconds for the 30k-op Facade.txt). Public so callers can
	// pre-set the progress bar's maximum before run() is invoked.
	static int estimateOps(BlockStmt* program);

private:
	Building* m_bldg;
	std::vector<std::unordered_map<std::string, Value>> m_scopes;
	bool m_failed = false;

	// Top-level user functions, keyed by name. Pointers are non-owning;
	// the AST keeps the FnDefStmt alive for the duration of run().
	std::unordered_map<std::string, FnDefStmt*> m_functions;

	// Last expression evaluated in a function body. eval() of a CallExpr
	// that resolves to a user function reads this after running the body.
	Value m_returnValue;

	// Shape grammar state.
	struct Shape {
		std::string group;   // set by useGroup(), persists across rule calls
		std::string block;
		std::string face;
		std::string axis;    // room-split axis (X for front/back, Z for left/right)
	};
	Shape m_currentShape;
	std::unordered_map<std::string, RuleDefStmt*> m_rules;

	// Snapshot taken right before each top-level statement during run().
	// Aligned with m_lastProgram->stmts: m_checkpoints[i].before is the
	// Building state captured before executing stmts[i]. partialRun rolls
	// back to whichever index it needs and replays from there.
	struct Checkpoint {
		Stmt* stmt;                  // non-owning; lives in m_lastProgram
		BuildingSnapshot before;
	};
	std::vector<Checkpoint> m_checkpoints;
	std::unique_ptr<BlockStmt> m_lastProgram;

	ProgressFn m_progress;
	int m_opsDone = 0;
	int m_opsTotal = 0;
	// Fire the progress callback every PROGRESS_GRANULARITY Building::* calls.
	// 500 keeps repaint cost below ~0.5% of total load time even for fast
	// builds while still feeling smooth (~130 frames over a 65k-op load).
	static constexpr int PROGRESS_GRANULARITY = 500;

	void exec(Stmt* s);
	Value eval(Expr* e);

	void pushScope();
	void popScope();
	Value* lookup(const std::string& name);
	void  declare(const std::string& name, Value v);
	void  assign(const std::string& name, Value v, int line);

	std::vector<Value> evalArgs(const std::vector<ExprPtr>& exprs);
	Value callBuiltinExpr(const std::string& name,
	                      const std::vector<Value>& args,
	                      int line);
	void  callBuiltinStmt(const std::string& receiver,
	                      const std::string& name,
	                      const std::vector<Value>& args,
	                      int line);
	// Returns true if `name` is a registered user function and was executed
	// (success or runtime error). Caller falls through to "unknown function"
	// only when this returns false.
	bool  tryCallUserFn(const std::string& name,
	                    const std::vector<Value>& args,
	                    int line);

	// Rule dispatch. tryCallRuleTopLevel handles the rule-as-call case from
	// callBuiltinExpr/Stmt: args = [user_params..., block, face, axis].
	// invokeRuleFromSplit is used by SplitStmt to dispatch each child piece
	// with the parent shape already set.
	bool  tryCallRuleTopLevel(const std::string& name,
	                          const std::vector<Value>& args,
	                          int line);
	void  invokeRuleFromSplit(RuleDefStmt* rule,
	                          const Value* indexArg,
	                          int line);

	void execSplit(SplitStmt* s);

	// Execute a single top-level statement in the run loop. Used by both
	// run() and partialRun() so the snapshot/exec/progress pattern lives
	// in one place. Pushes a fresh checkpoint before exec.
	void runTopLevelStmt(Stmt* s);

	// Replay newProgram->stmts[fromIdx..end] against a Building state that
	// has already been restored from m_checkpoints[fromIdx].before. Caller
	// is responsible for the restore. Truncates m_checkpoints down to
	// fromIdx and refills as it executes.
	bool partialRun(BlockStmt* newProgram, int fromIdx);

	// AST diff: walks both programs' top-level stmts in lockstep with
	// astEquals; returns the first index that differs, or
	// min(old.size, new.size) if a prefix matches but lengths differ.
	int findFirstDiff(BlockStmt* oldProg, BlockStmt* newProg) const;

	void error(int line, const std::string& msg);
};

} // namespace edifice
