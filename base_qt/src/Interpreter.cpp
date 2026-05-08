// SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
#include "Interpreter.h"
#include "Building.hpp"

#include <cstdio>
#include <iostream>
#include <sstream>

namespace edifice {

// ---------- Top-level entry ---------------------------------------------
bool Interpreter::run(std::unique_ptr<BlockStmt> program) {
	if (!program) return true;
	m_failed = false;
	m_opsDone = 0;
	m_opsTotal = estimateOps(program.get());
	if (m_progress) m_progress(0, m_opsTotal);  // initial 0% paint
	m_checkpoints.clear();
	m_checkpoints.reserve(program->stmts.size());
	m_currentShape = Shape{};   // fresh shape stack; m_currentShape.group reset
	m_functions.clear();
	m_rules.clear();
	// Full-reset path needs a clean Building. Without this, runOrPartial's
	// fallback to run() (when the AST diff hits index 0) would try to
	// re-execute makeGroup / createBox / etc. on top of the previous
	// render's state. Caller is responsible for having made the GL context
	// current before invoking us; clear() invokes glDelete* on stale
	// handles.
	if (m_bldg) m_bldg->clear();
	pushScope();
	for (auto& s : program->stmts) {
		if (m_failed) break;
		runTopLevelStmt(s.get());
	}
	popScope();
	if (m_progress) m_progress(m_opsTotal, m_opsTotal);  // ensure final 100%
	// Take ownership for future diffs / partial replays.
	m_lastProgram = std::move(program);
	return !m_failed;
}

bool Interpreter::run(BlockStmt* programNonOwning) {
	// Adapter for the old raw-pointer signature. The new run() takes
	// ownership; if the caller doesn't have a unique_ptr, we run without
	// retaining for diff (m_lastProgram stays as whatever it was). Used
	// by callers that don't care about incremental.
	if (!programNonOwning) return true;
	m_failed = false;
	m_opsDone = 0;
	m_opsTotal = estimateOps(programNonOwning);
	if (m_progress) m_progress(0, m_opsTotal);
	m_checkpoints.clear();
	m_currentShape = Shape{};
	m_functions.clear();
	m_rules.clear();
	if (m_bldg) m_bldg->clear();
	pushScope();
	for (auto& s : programNonOwning->stmts) {
		if (m_failed) break;
		runTopLevelStmt(s.get());
	}
	popScope();
	if (m_progress) m_progress(m_opsTotal, m_opsTotal);
	// Don't update m_lastProgram. Caller didn't transfer ownership, so
	// holding the pointer would be unsafe.
	return !m_failed;
}

void Interpreter::runTopLevelStmt(Stmt* s) {
	// Capture state before this stmt's side effects so a future partialRun
	// can roll back to here. Snapshot is cheap relative to the work the
	// stmt itself does for typical scripts (a few MB peak vs. seconds of
	// surfaceSplit work in deeper rule bodies).
	m_checkpoints.push_back({s, m_bldg->snapshot()});
	exec(s);
}

int Interpreter::lastTopLevelCount() const {
	return m_lastProgram ? (int)m_lastProgram->stmts.size() : 0;
}

// ---------- AST structural equality -------------------------------------
namespace {
	// Forward decls so the two functions can mutually recurse.
	bool astEqualsExpr(const Expr* a, const Expr* b);
	bool astEqualsStmt(const Stmt* a, const Stmt* b);

	bool astEqualsExpr(const Expr* a, const Expr* b) {
		if (a == b) return true;
		if (!a || !b) return false;

		if (auto* na = dynamic_cast<const NumLit*>(a)) {
			auto* nb = dynamic_cast<const NumLit*>(b);
			if (!nb) return false;
			if (na->value.kind != nb->value.kind) return false;
			if (na->value.kind == Value::Kind::Int)    return na->value.i == nb->value.i;
			if (na->value.kind == Value::Kind::Double) return na->value.d == nb->value.d;
			return true;
		}
		if (auto* sa = dynamic_cast<const StrLit*>(a)) {
			auto* sb = dynamic_cast<const StrLit*>(b);
			return sb && sa->value == sb->value;
		}
		if (auto* ia = dynamic_cast<const IdentRef*>(a)) {
			auto* ib = dynamic_cast<const IdentRef*>(b);
			return ib && ia->name == ib->name;
		}
		if (auto* aa = dynamic_cast<const ArrayLit*>(a)) {
			auto* ab = dynamic_cast<const ArrayLit*>(b);
			if (!ab || aa->elems.size() != ab->elems.size()) return false;
			for (size_t i = 0; i < aa->elems.size(); ++i) {
				if (!astEqualsExpr(aa->elems[i].get(), ab->elems[i].get())) return false;
			}
			return true;
		}
		if (auto* xa = dynamic_cast<const IndexExpr*>(a)) {
			auto* xb = dynamic_cast<const IndexExpr*>(b);
			return xb && astEqualsExpr(xa->container.get(), xb->container.get())
			          && astEqualsExpr(xa->index.get(),     xb->index.get());
		}
		if (auto* ua = dynamic_cast<const UnaryExpr*>(a)) {
			auto* ub = dynamic_cast<const UnaryExpr*>(b);
			return ub && ua->op == ub->op && astEqualsExpr(ua->rhs.get(), ub->rhs.get());
		}
		if (auto* ba = dynamic_cast<const BinaryExpr*>(a)) {
			auto* bb = dynamic_cast<const BinaryExpr*>(b);
			return bb && ba->op == bb->op
			          && astEqualsExpr(ba->lhs.get(), bb->lhs.get())
			          && astEqualsExpr(ba->rhs.get(), bb->rhs.get());
		}
		if (auto* ra = dynamic_cast<const RangeExpr*>(a)) {
			auto* rb = dynamic_cast<const RangeExpr*>(b);
			return rb && astEqualsExpr(ra->lo.get(), rb->lo.get())
			          && astEqualsExpr(ra->hi.get(), rb->hi.get());
		}
		if (auto* ca = dynamic_cast<const CallExpr*>(a)) {
			auto* cb = dynamic_cast<const CallExpr*>(b);
			if (!cb) return false;
			if (ca->callee != cb->callee) return false;
			if (ca->receiver != cb->receiver) return false;
			if (ca->args.size() != cb->args.size()) return false;
			for (size_t i = 0; i < ca->args.size(); ++i) {
				if (!astEqualsExpr(ca->args[i].get(), cb->args[i].get())) return false;
			}
			return true;
		}
		return false;  // unknown expr type, conservatively unequal
	}

	bool astEqualsStmt(const Stmt* a, const Stmt* b) {
		if (a == b) return true;
		if (!a || !b) return false;

		if (auto* la = dynamic_cast<const LetStmt*>(a)) {
			auto* lb = dynamic_cast<const LetStmt*>(b);
			return lb && la->name == lb->name && astEqualsExpr(la->value.get(), lb->value.get());
		}
		if (auto* aa = dynamic_cast<const AssignStmt*>(a)) {
			auto* ab = dynamic_cast<const AssignStmt*>(b);
			return ab && aa->name == ab->name && astEqualsExpr(aa->value.get(), ab->value.get());
		}
		if (auto* ta = dynamic_cast<const TupleAssignStmt*>(a)) {
			auto* tb = dynamic_cast<const TupleAssignStmt*>(b);
			if (!tb || ta->names.size() != tb->names.size()) return false;
			for (size_t i = 0; i < ta->names.size(); ++i) {
				if (!astEqualsExpr(ta->names[i].get(), tb->names[i].get())) return false;
			}
			return astEqualsExpr(ta->call.get(), tb->call.get());
		}
		if (auto* fa = dynamic_cast<const ForStmt*>(a)) {
			auto* fb = dynamic_cast<const ForStmt*>(b);
			return fb && fa->var == fb->var
			          && astEqualsExpr(fa->iterable.get(), fb->iterable.get())
			          && astEqualsStmt(fa->body.get(),     fb->body.get());
		}
		if (auto* ia = dynamic_cast<const IfStmt*>(a)) {
			auto* ib = dynamic_cast<const IfStmt*>(b);
			if (!ib) return false;
			if (!astEqualsExpr(ia->cond.get(), ib->cond.get())) return false;
			if (!astEqualsStmt(ia->thenBlk.get(), ib->thenBlk.get())) return false;
			return astEqualsStmt(ia->elseStmt.get(), ib->elseStmt.get());
		}
		if (auto* ba = dynamic_cast<const BlockStmt*>(a)) {
			auto* bb = dynamic_cast<const BlockStmt*>(b);
			if (!bb || ba->stmts.size() != bb->stmts.size()) return false;
			for (size_t i = 0; i < ba->stmts.size(); ++i) {
				if (!astEqualsStmt(ba->stmts[i].get(), bb->stmts[i].get())) return false;
			}
			return true;
		}
		if (auto* ca = dynamic_cast<const CallStmt*>(a)) {
			auto* cb = dynamic_cast<const CallStmt*>(b);
			return cb && astEqualsExpr(ca->call.get(), cb->call.get());
		}
		if (auto* fa = dynamic_cast<const FnDefStmt*>(a)) {
			auto* fb = dynamic_cast<const FnDefStmt*>(b);
			if (!fb || fa->name != fb->name || fa->params != fb->params) return false;
			return astEqualsStmt(fa->body.get(), fb->body.get());
		}
		if (auto* ra = dynamic_cast<const RuleDefStmt*>(a)) {
			auto* rb = dynamic_cast<const RuleDefStmt*>(b);
			if (!rb || ra->name != rb->name || ra->params != rb->params) return false;
			return astEqualsStmt(ra->body.get(), rb->body.get());
		}
		if (auto* sa = dynamic_cast<const SplitStmt*>(a)) {
			auto* sb = dynamic_cast<const SplitStmt*>(b);
			if (!sb) return false;
			if (sa->childRule != sb->childRule) return false;
			if (sa->passIndex != sb->passIndex) return false;
			if (!astEqualsExpr(sa->axis.get(), sb->axis.get())) return false;
			if (!astEqualsExpr(sa->pcts.get(), sb->pcts.get())) return false;
			return true;
		}
		return false;
	}
}

int Interpreter::findFirstDiff(BlockStmt* oldProg, BlockStmt* newProg) const {
	if (!oldProg || !newProg) return 0;
	const int n = (int)std::min(oldProg->stmts.size(), newProg->stmts.size());
	for (int i = 0; i < n; ++i) {
		if (!astEqualsStmt(oldProg->stmts[i].get(), newProg->stmts[i].get())) {
			return i;
		}
	}
	// Prefix matches; difference is past the shorter program's end.
	return n;
}

bool Interpreter::partialRun(BlockStmt* newProgram, int fromIdx) {
	if (!newProgram) return true;
	if (fromIdx < 0) fromIdx = 0;
	if (fromIdx > (int)m_checkpoints.size()) fromIdx = (int)m_checkpoints.size();

	// Restore Building to the state captured before old stmt fromIdx.
	// The checkpoint at fromIdx (if it exists) is the snapshot taken BEFORE
	// executing the old fromIdx'th stmt. Identical prefix means the new
	// program reaches the same state if we resume from there.
	if (fromIdx < (int)m_checkpoints.size()) {
		m_bldg->restore(m_checkpoints[fromIdx].before);
	}
	// Truncate; we'll refill as we replay.
	m_checkpoints.resize(fromIdx);

	// Op-count for the partial replay only: the suffix newProgram->stmts[fromIdx..end].
	int partialTotal = 0;
	{
		// Reuse the static estimateOps machinery on the suffix.
		// Build a temporary BlockStmt-like scope: just sum each stmt.
		// We don't have a public API for partial estimation, so call the
		// internal countOps via a small helper. Easiest: estimateOps on a
		// fake program containing only the suffix. But that requires
		// reparenting unique_ptrs. Quick workaround: estimate the full
		// program and the prefix separately, subtract.
		int full   = estimateOps(newProgram);
		int prefix = 0;
		BlockStmt prefixOnly;
		// Move the first `fromIdx` stmts into a temporary, estimate, then
		// move them back. unique_ptrs make this awkward; easier to build a
		// non-owning view via raw pointers and a helper. For the progress
		// bar we just need an approximate number, so use full minus a
		// rough prefix estimate by re-counting node types.
		// (Conservative quick path: just use `full` so the bar shows the
		// total op-count, not just the suffix. The progress will read low
		// because done starts from 0 but the total is for the full program.
		// UX bug, not a correctness bug. Refine if needed.)
		(void)prefix;
		(void)prefixOnly;
		partialTotal = full;
	}
	m_opsTotal = partialTotal;
	m_opsDone = 0;
	if (m_progress) m_progress(0, m_opsTotal);

	m_failed = false;
	pushScope();
	for (size_t i = (size_t)fromIdx; i < newProgram->stmts.size(); ++i) {
		if (m_failed) break;
		runTopLevelStmt(newProgram->stmts[i].get());
	}
	popScope();
	if (m_progress) m_progress(m_opsTotal, m_opsTotal);
	return !m_failed;
}

bool Interpreter::runOrPartial(std::unique_ptr<BlockStmt> newProgram) {
	if (!newProgram) return true;
	// First call (no previous AST) → full run.
	if (!m_lastProgram) {
		return run(std::move(newProgram));
	}
	// Find the first index where the top-level stmts differ.
	const int fromIdx = findFirstDiff(m_lastProgram.get(), newProgram.get());
	const int oldCount = (int)m_lastProgram->stmts.size();
	const int newCount = (int)newProgram->stmts.size();

	// If diff is at or before index 0, or if the previous run didn't get
	// far enough to checkpoint that index, do a full run from scratch.
	if (fromIdx <= 0 || fromIdx >= (int)m_checkpoints.size()) {
		return run(std::move(newProgram));
	}
	// Identical prefix and equal lengths and no diff inside → no-op.
	if (fromIdx == oldCount && fromIdx == newCount) {
		m_lastProgram = std::move(newProgram);
		return true;
	}

	// Replay the suffix.
	BlockStmt* newRaw = newProgram.get();
	bool ok = partialRun(newRaw, fromIdx);
	if (ok) {
		m_lastProgram = std::move(newProgram);
	}
	return ok;
}

// ---------- Op-count estimator (static, AST-only) -----------------------
namespace {
	// Top-level symbol table for the estimator. Maps `let X = ArrayLit`
	// names to the array's compile-time size. Lets us resolve the size of
	// `FLOOR_PCTS`/etc. when they're passed by name into multiSplit.
	using SymTable = std::unordered_map<std::string, int>;

	// Returns -1 if the iterable / array can't be statically sized; otherwise
	// the count of elements / iterations.
	int staticArraySize(Expr* e, const SymTable& syms) {
		if (auto* a = dynamic_cast<ArrayLit*>(e)) return (int)a->elems.size();
		if (auto* id = dynamic_cast<IdentRef*>(e)) {
			auto it = syms.find(id->name);
			if (it != syms.end()) return it->second;
		}
		return -1;
	}

	int staticIterCount(Expr* e, const SymTable& syms) {
		// Range: lo..hi where both sides are int literals (or unary-minus
		// of one). Anything else gives up.
		if (auto* r = dynamic_cast<RangeExpr*>(e)) {
			auto asInt = [](Expr* x, int64_t* out) -> bool {
				if (auto* n = dynamic_cast<NumLit*>(x)) {
					if (n->value.isInt()) { *out = n->value.asInt(); return true; }
					if (n->value.isDouble()) { *out = (int64_t)n->value.asDouble(); return true; }
				}
				if (auto* u = dynamic_cast<UnaryExpr*>(x)) {
					if (u->op == "-") {
						int64_t v = 0;
						if (auto* n = dynamic_cast<NumLit*>(u->rhs.get())) {
							if (n->value.isNumber()) { v = n->value.asInt(); *out = -v; return true; }
						}
					}
				}
				return false;
			};
			int64_t lo = 0, hi = 0;
			if (!asInt(r->lo.get(), &lo) || !asInt(r->hi.get(), &hi)) return -1;
			return hi > lo ? (int)(hi - lo) : 0;
		}
		return staticArraySize(e, syms);
	}

	// Counts statement-level Building::* calls a program will emit.
	int countOps(Stmt* s, const SymTable& syms);

	int countOpsBlock(BlockStmt* b, const SymTable& syms) {
		if (!b) return 0;
		int n = 0;
		for (auto& sub : b->stmts) n += countOps(sub.get(), syms);
		return n;
	}

	// If `value` is a `multiSplit(...)` CallExpr, return the number of
	// surfaceSplit ops it'll perform (= pcts array length); otherwise -1.
	int multiSplitOpCount(Expr* value, const SymTable& syms) {
		auto* call = dynamic_cast<CallExpr*>(value);
		if (!call || !call->receiver.empty()) return -1;
		if (call->callee != "multiSplit") return -1;
		if (call->args.size() != 5) return -1;
		return staticArraySize(call->args[4].get(), syms);
	}

	int countOps(Stmt* s, const SymTable& syms) {
		if (!s) return 0;
		// Plain calls and tuple assignments dispatch one Building::* op.
		if (dynamic_cast<CallStmt*>(s))        return 1;
		if (dynamic_cast<TupleAssignStmt*>(s)) return 1;
		// `name = obj(...)` reroutes to Building::createBox (1 op). A
		// `name = multiSplit(...)` chains N surfaceSplits.
		if (auto* a = dynamic_cast<AssignStmt*>(s)) {
			if (auto* call = dynamic_cast<CallExpr*>(a->value.get())) {
				if (call->callee == "obj" && call->receiver.empty()) return 1;
			}
			int ms = multiSplitOpCount(a->value.get(), syms);
			if (ms >= 0) return ms;
			return 0;
		}
		// `let name = multiSplit(...)`. Same accounting as the assign case.
		if (auto* l = dynamic_cast<LetStmt*>(s)) {
			int ms = multiSplitOpCount(l->value.get(), syms);
			if (ms >= 0) return ms;
			return 0;
		}
		if (auto* b = dynamic_cast<BlockStmt*>(s)) return countOpsBlock(b, syms);
		if (auto* f = dynamic_cast<ForStmt*>(s)) {
			int iters = staticIterCount(f->iterable.get(), syms);
			int body  = countOpsBlock(f->body.get(), syms);
			if (iters < 0) return body;  // unknown; best-effort under-count
			return iters * body;
		}
		if (auto* i = dynamic_cast<IfStmt*>(s)) {
			// Conservative: take whichever branch has more ops. Either branch
			// might run; over-count slightly is fine, under-count is annoying.
			int t = countOpsBlock(i->thenBlk.get(), syms);
			int e = 0;
			if (i->elseStmt) {
				if (auto* eb = dynamic_cast<BlockStmt*>(i->elseStmt.get())) e = countOpsBlock(eb, syms);
				else                                                         e = countOps(i->elseStmt.get(), syms);
			}
			return t > e ? t : e;
		}
		// Any other purely-control statement → 0.
		return 0;
	}

	// First pass: gather sizes of top-level `let NAME = [...]` bindings, so
	// the estimator can resolve `multiSplit(g, b, f, axis, FLOOR_PCTS)` to
	// the array's element count instead of giving up.
	void collectTopLevelArrays(BlockStmt* program, SymTable& out) {
		if (!program) return;
		for (auto& s : program->stmts) {
			auto* l = dynamic_cast<LetStmt*>(s.get());
			if (!l) continue;
			if (auto* arr = dynamic_cast<ArrayLit*>(l->value.get())) {
				out[l->name] = (int)arr->elems.size();
			}
		}
	}
}

int Interpreter::estimateOps(BlockStmt* program) {
	SymTable syms;
	collectTopLevelArrays(program, syms);
	return countOpsBlock(program, syms);
}

// ---------- Scope management --------------------------------------------
void Interpreter::pushScope() { m_scopes.emplace_back(); }
void Interpreter::popScope()  { if (!m_scopes.empty()) m_scopes.pop_back(); }

Value* Interpreter::lookup(const std::string& name) {
	for (auto it = m_scopes.rbegin(); it != m_scopes.rend(); ++it) {
		auto found = it->find(name);
		if (found != it->end()) return &found->second;
	}
	return nullptr;
}

void Interpreter::declare(const std::string& name, Value v) {
	if (m_scopes.empty()) pushScope();
	m_scopes.back()[name] = std::move(v);
}

void Interpreter::assign(const std::string& name, Value v, int line) {
	if (Value* existing = lookup(name)) { *existing = std::move(v); return; }
	// No existing binding; auto-declare in current scope. This matches
	// gen_facade.py's "first assignment defines" feel and avoids having
	// to write `let` twice.
	declare(name, std::move(v));
	(void)line;
}

void Interpreter::error(int line, const std::string& msg) {
	std::cerr << "script:" << line << ": " << msg << std::endl;
	m_failed = true;
}

// ---------- Statement execution -----------------------------------------
void Interpreter::exec(Stmt* s) {
	if (!s || m_failed) return;

	if (auto* b = dynamic_cast<BlockStmt*>(s)) {
		pushScope();
		for (auto& sub : b->stmts) {
			if (m_failed) break;
			exec(sub.get());
		}
		popScope();
		return;
	}
	if (auto* l = dynamic_cast<LetStmt*>(s)) {
		Value v = eval(l->value.get());
		if (m_failed) return;
		declare(l->name, std::move(v));
		return;
	}
	if (auto* fn = dynamic_cast<FnDefStmt*>(s)) {
		// Top-level only. Last definition wins for a given name.
		m_functions[fn->name] = fn;
		return;
	}
	if (auto* r = dynamic_cast<RuleDefStmt*>(s)) {
		m_rules[r->name] = r;
		return;
	}
	if (auto* sp = dynamic_cast<SplitStmt*>(s)) {
		execSplit(sp);
		return;
	}
	if (auto* a = dynamic_cast<AssignStmt*>(s)) {
		// Special case: `name = obj(box, ...)` reroutes to Building::createBox
		// with `name` prepended. obj() doesn't exist as a builtin expression.
		if (auto* call = dynamic_cast<CallExpr*>(a->value.get())) {
			if (call->callee == "obj" && call->receiver.empty()) {
				std::vector<Value> args = evalArgs(call->args);
				if (m_failed) return;
				args.insert(args.begin(), Value::makeString(a->name));
				callBuiltinStmt("", "obj", args, a->line);
				return;
			}
		}
		Value v = eval(a->value.get());
		if (m_failed) return;
		assign(a->name, std::move(v), a->line);
		return;
	}
	if (auto* t = dynamic_cast<TupleAssignStmt*>(s)) {
		// Resolve LHS names to strings, prepend them to the call, dispatch.
		std::vector<Value> head;
		head.reserve(t->names.size());
		for (auto& n : t->names) {
			Value nv = eval(n.get());
			if (m_failed) return;
			if (!nv.isString()) {
				error(t->line, "tuple assignment LHS must be a string/identifier");
				return;
			}
			head.push_back(std::move(nv));
		}
		std::vector<Value> rest = evalArgs(t->call->args);
		if (m_failed) return;
		std::vector<Value> all = std::move(head);
		all.insert(all.end(),
		           std::make_move_iterator(rest.begin()),
		           std::make_move_iterator(rest.end()));
		callBuiltinStmt(t->call->receiver, t->call->callee, all, t->line);
		return;
	}
	if (auto* c = dynamic_cast<CallStmt*>(s)) {
		std::vector<Value> args = evalArgs(c->call->args);
		if (m_failed) return;
		callBuiltinStmt(c->call->receiver, c->call->callee, args, c->line);
		return;
	}
	if (auto* f = dynamic_cast<ForStmt*>(s)) {
		Value it = eval(f->iterable.get());
		if (m_failed) return;
		std::vector<Value> seq;
		if (it.isArray()) {
			seq = it.arr;
		} else {
			error(f->line, "for: iterable must be a range or array");
			return;
		}
		for (auto& v : seq) {
			if (m_failed) break;
			pushScope();
			declare(f->var, v);
			for (auto& sub : f->body->stmts) {
				if (m_failed) break;
				exec(sub.get());
			}
			popScope();
		}
		return;
	}
	if (auto* i = dynamic_cast<IfStmt*>(s)) {
		Value c = eval(i->cond.get());
		if (m_failed) return;
		if (c.isTruthy()) {
			exec(i->thenBlk.get());
		} else if (i->elseStmt) {
			exec(i->elseStmt.get());
		}
		return;
	}
	error(s->line, "unknown statement type");
}

// ---------- Expression evaluation ---------------------------------------
std::vector<Value> Interpreter::evalArgs(const std::vector<ExprPtr>& exprs) {
	std::vector<Value> out;
	out.reserve(exprs.size());
	for (auto& e : exprs) {
		Value v = eval(e.get());
		if (m_failed) return out;
		out.push_back(std::move(v));
	}
	return out;
}

Value Interpreter::eval(Expr* e) {
	if (!e || m_failed) return {};

	if (auto* n = dynamic_cast<NumLit*>(e)) return n->value;
	if (auto* s = dynamic_cast<StrLit*>(e)) return Value::makeString(s->value);

	if (auto* id = dynamic_cast<IdentRef*>(e)) {
		if (Value* v = lookup(id->name)) return *v;
		// Bare unknown identifier is treated as its literal name (string).
		// This is the magic that lets the script write `front`, `Y`, `box`,
		// etc., as enum-like tags without having to quote them.
		return Value::makeString(id->name);
	}

	if (auto* a = dynamic_cast<ArrayLit*>(e)) {
		std::vector<Value> elems;
		elems.reserve(a->elems.size());
		for (auto& el : a->elems) {
			Value v = eval(el.get());
			if (m_failed) return {};
			elems.push_back(std::move(v));
		}
		return Value::makeArray(std::move(elems));
	}

	if (auto* idx = dynamic_cast<IndexExpr*>(e)) {
		Value c = eval(idx->container.get());
		if (m_failed) return {};
		Value k = eval(idx->index.get());
		if (m_failed) return {};
		if (!c.isArray()) { error(idx->line, "index target is not an array"); return {}; }
		if (!k.isNumber()) { error(idx->line, "index must be a number"); return {}; }
		int64_t i = k.asInt();
		if (i < 0 || (size_t)i >= c.arr.size()) {
			std::ostringstream os;
			os << "index " << i << " out of range [0," << c.arr.size() << ")";
			error(idx->line, os.str());
			return {};
		}
		return c.arr[(size_t)i];
	}

	if (auto* r = dynamic_cast<RangeExpr*>(e)) {
		Value lo = eval(r->lo.get()); if (m_failed) return {};
		Value hi = eval(r->hi.get()); if (m_failed) return {};
		if (!lo.isNumber() || !hi.isNumber()) {
			error(r->line, "range bounds must be numbers");
			return {};
		}
		int64_t a = lo.asInt(), b = hi.asInt();
		std::vector<Value> seq;
		if (b > a) seq.reserve((size_t)(b - a));
		for (int64_t v = a; v < b; ++v) seq.push_back(Value::makeInt(v));
		return Value::makeArray(std::move(seq));
	}

	if (auto* u = dynamic_cast<UnaryExpr*>(e)) {
		Value v = eval(u->rhs.get());
		if (m_failed) return {};
		if (u->op == "-") {
			if (v.isInt())    return Value::makeInt(-v.asInt());
			if (v.isDouble()) return Value::makeDouble(-v.asDouble());
			error(u->line, "unary - on non-number");
			return {};
		}
		if (u->op == "!") return v.isTruthy() ? Value::makeInt(0) : Value::makeInt(1);
		error(u->line, "unknown unary op " + u->op);
		return {};
	}

	if (auto* b = dynamic_cast<BinaryExpr*>(e)) {
		Value L = eval(b->lhs.get()); if (m_failed) return {};
		Value R = eval(b->rhs.get()); if (m_failed) return {};
		const std::string& op = b->op;

		// Comparison ops
		auto cmpNum = [&](double l, double r) -> Value {
			if (op == "<")  return Value::makeInt(l <  r);
			if (op == ">")  return Value::makeInt(l >  r);
			if (op == "<=") return Value::makeInt(l <= r);
			if (op == ">=") return Value::makeInt(l >= r);
			if (op == "==") return Value::makeInt(l == r);
			if (op == "!=") return Value::makeInt(l != r);
			error(b->line, "unknown comparison op " + op);
			return {};
		};
		if (op == "<" || op == ">" || op == "<=" || op == ">=" ||
		    op == "==" || op == "!=") {
			if (L.isNumber() && R.isNumber()) return cmpNum(L.asDouble(), R.asDouble());
			if (op == "==" || op == "!=") {
				bool eq = (L.kind == R.kind) &&
				          (L.isString() ? L.s == R.s : L.toString() == R.toString());
				return Value::makeInt(op == "==" ? eq : !eq);
			}
			error(b->line, "comparison " + op + " on non-numeric");
			return {};
		}

		// Logical
		if (op == "&&") return Value::makeInt(L.isTruthy() && R.isTruthy());
		if (op == "||") return Value::makeInt(L.isTruthy() || R.isTruthy());

		// Arithmetic
		if (!L.isNumber() || !R.isNumber()) {
			error(b->line, "arithmetic op " + op + " requires numbers");
			return {};
		}
		bool wantDouble = L.isDouble() || R.isDouble() || op == "/";
		if (op == "+") return wantDouble ? Value::makeDouble(L.asDouble() + R.asDouble())
		                                : Value::makeInt(L.asInt() + R.asInt());
		if (op == "-") return wantDouble ? Value::makeDouble(L.asDouble() - R.asDouble())
		                                : Value::makeInt(L.asInt() - R.asInt());
		if (op == "*") return wantDouble ? Value::makeDouble(L.asDouble() * R.asDouble())
		                                : Value::makeInt(L.asInt() * R.asInt());
		if (op == "/") {
			double rv = R.asDouble();
			if (rv == 0.0) { error(b->line, "divide by zero"); return {}; }
			return Value::makeDouble(L.asDouble() / rv);
		}
		if (op == "%") {
			int64_t rv = R.asInt();
			if (rv == 0) { error(b->line, "modulo by zero"); return {}; }
			return Value::makeInt(L.asInt() % rv);
		}
		error(b->line, "unknown binary op " + op);
		return {};
	}

	if (auto* c = dynamic_cast<CallExpr*>(e)) {
		std::vector<Value> args = evalArgs(c->args);
		if (m_failed) return {};
		// Method-call expressions are unusual; dispatch as builtin and
		// require a return value. Currently only `format`, `len` are valid
		// expression-level calls.
		return callBuiltinExpr(c->callee, args, c->line);
	}

	error(e->line, "unknown expression type");
	return {};
}

// ---------- Builtin call dispatch ---------------------------------------
namespace {
	// printf-style formatter. Accepts %s, %d, %02d (and other widths), %f.
	// Returns Value::makeString or sets *err on failure.
	Value formatBuiltin(const std::vector<Value>& args, std::string* err) {
		if (args.empty() || !args[0].isString()) {
			*err = "format: first arg must be a string template";
			return {};
		}
		const std::string& tmpl = args[0].asString();
		std::ostringstream out;
		size_t ai = 1;
		for (size_t i = 0; i < tmpl.size(); ) {
			if (tmpl[i] != '%') { out << tmpl[i++]; continue; }
			++i;
			if (i < tmpl.size() && tmpl[i] == '%') { out << '%'; ++i; continue; }
			// flags + width
			std::string spec;
			while (i < tmpl.size() && (tmpl[i] == '0' || tmpl[i] == '-' || tmpl[i] == '+' || tmpl[i] == ' ')) {
				spec += tmpl[i++];
			}
			while (i < tmpl.size() && tmpl[i] >= '0' && tmpl[i] <= '9') {
				spec += tmpl[i++];
			}
			if (i < tmpl.size() && tmpl[i] == '.') {
				spec += tmpl[i++];
				while (i < tmpl.size() && tmpl[i] >= '0' && tmpl[i] <= '9') {
					spec += tmpl[i++];
				}
			}
			if (i >= tmpl.size()) { *err = "format: trailing %"; return {}; }
			char type = tmpl[i++];
			if (ai >= args.size()) { *err = "format: too few arguments for template"; return {}; }
			char buf[128];
			std::string fmt = "%" + spec + type;
			switch (type) {
				case 's': {
					std::string s = args[ai].isString() ? args[ai].asString() : args[ai].toString();
					if (spec.empty()) { out << s; }
					else { snprintf(buf, sizeof(buf), fmt.c_str(), s.c_str()); out << buf; }
					break;
				}
				case 'd': case 'i':
					snprintf(buf, sizeof(buf), fmt.c_str(), (int)args[ai].asInt()); out << buf; break;
				case 'f': case 'g': case 'e':
					snprintf(buf, sizeof(buf), fmt.c_str(), args[ai].asDouble()); out << buf; break;
				default:
					*err = std::string("format: unknown type %") + type; return {};
			}
			++ai;
		}
		return Value::makeString(out.str());
	}
}

Value Interpreter::callBuiltinExpr(const std::string& name,
                                    const std::vector<Value>& args,
                                    int line) {
	if (name == "format") {
		std::string err;
		Value v = formatBuiltin(args, &err);
		if (!err.empty()) { error(line, err); return {}; }
		return v;
	}
	if (name == "len") {
		if (args.size() != 1) { error(line, "len: expected 1 arg"); return {}; }
		if (args[0].isArray())  return Value::makeInt((int64_t)args[0].arr.size());
		if (args[0].isString()) return Value::makeInt((int64_t)args[0].asString().size());
		error(line, "len: arg must be array or string");
		return {};
	}
	if (name == "multiSplit") {
		// Chain N surfaceSplits along the same axis to subdivide a face into
		// N+1 pieces. Replaces the script idiom of an 18-iteration for-loop
		// of surfaceSplit calls. Args: (group, block, face, axis, pcts[]).
		// Returns an array of N+1 auto-generated piece names in order.
		if (args.size() != 5) {
			error(line, "multiSplit: expected (group, block, face, axis, pcts[])");
			return {};
		}
		if (!args[0].isString() || !args[1].isString() || !args[2].isString() || !args[3].isString()) {
			error(line, "multiSplit: first 4 args must be strings/identifiers");
			return {};
		}
		if (!args[4].isArray()) {
			error(line, "multiSplit: 5th arg must be array of percentages");
			return {};
		}
		const std::string group = args[0].asString();
		const std::string block = args[1].asString();
		const std::string axis  = args[3].asString();
		const auto& pcts = args[4].arr;
		if (pcts.empty()) {
			// No splits → return [face] unchanged.
			std::vector<Value> out;
			out.push_back(Value::makeString(args[2].asString()));
			return Value::makeArray(std::move(out));
		}
		// Per-call counter so generated names don't collide between
		// successive multiSplit calls in the same load.
		static int s_msCounter = 0;
		const int c = s_msCounter++;
		auto pieceName = [c](size_t i) {
			return std::string("__ms_") + std::to_string(c) + "_p" + std::to_string(i);
		};
		auto tempName = [c](size_t i) {
			return std::string("__ms_") + std::to_string(c) + "_t" + std::to_string(i);
		};
		std::vector<Value> pieces;
		pieces.reserve(pcts.size() + 1);
		std::string currentFace = args[2].asString();
		for (size_t i = 0; i < pcts.size(); ++i) {
			if (!pcts[i].isNumber()) {
				error(line, "multiSplit: pcts entry must be a number");
				return {};
			}
			const std::string p = pieceName(i);
			const std::string remainder = (i + 1 == pcts.size()) ? pieceName(i + 1) : tempName(i);
			m_bldg->surfaceSplit(p, remainder, group, block, currentFace, axis, (float)pcts[i].asDouble());
			// Each chained surfaceSplit counts as one op for progress.
			++m_opsDone;
			if (m_progress && (m_opsDone % PROGRESS_GRANULARITY == 0)) {
				m_progress(m_opsDone, m_opsTotal);
			}
			pieces.push_back(Value::makeString(p));
			currentFace = remainder;
		}
		pieces.push_back(Value::makeString(currentFace));
		return Value::makeArray(std::move(pieces));
	}
	if (name == "faceAxis") {
		// 0-arg: returns the current shape's room-split axis as a string.
		// Used inside rule bodies that need to split along the face's
		// natural side direction (X for front/back, Z for left/right).
		if (!args.empty()) { error(line, "faceAxis: no args expected"); return {}; }
		return Value::makeString(m_currentShape.axis);
	}
	// Rule called in expression context. Runs as top-level (sets shape from
	// args), returns Null (rules don't produce values).
	if (tryCallRuleTopLevel(name, args, line)) {
		return {};
	}
	// Builtin lookup miss: try user-defined fn. If it ran, return whatever
	// the body left in m_returnValue (currently always {} since fn doesn't
	// have an explicit return mechanism, fine for procedures).
	if (tryCallUserFn(name, args, line)) {
		return m_returnValue;
	}
	error(line, "unknown function: " + name);
	return {};
}

bool Interpreter::tryCallUserFn(const std::string& name,
                                 const std::vector<Value>& args,
                                 int line) {
	auto it = m_functions.find(name);
	if (it == m_functions.end()) return false;
	FnDefStmt* fn = it->second;
	if (args.size() != fn->params.size()) {
		std::ostringstream os;
		os << name << ": expected " << fn->params.size()
		   << " args, got " << args.size();
		error(line, os.str());
		m_returnValue = {};
		return true;
	}
	// Push a fresh scope on top of current scopes for params + locals.
	// Top-level lets remain visible via the lookup chain. Closures over
	// caller-local vars would require isolating to just the global scope
	// here; deferred until any script needs it.
	pushScope();
	for (size_t i = 0; i < fn->params.size(); ++i) {
		m_scopes.back()[fn->params[i]] = args[i];
	}
	m_returnValue = {};
	for (auto& s : fn->body->stmts) {
		if (m_failed) break;
		exec(s.get());
	}
	popScope();
	return true;
}

// Dispatch a statement-level call to Building::*. `receiver` is the method-
// call left-hand side ("tower" in tower.insert(...)) or empty for free
// function calls.
void Interpreter::callBuiltinStmt(const std::string& receiver,
                                   const std::string& name,
                                   const std::vector<Value>& args,
                                   int line) {
	// Method call: prepend receiver as first arg. tower.insert(x) ↔ insert(tower, x).
	// MUST happen before requireStr/requireNum lambdas are defined so they
	// capture A (with receiver) and not the bare args vector.
	std::vector<Value> all;
	if (!receiver.empty()) {
		all.reserve(args.size() + 1);
		all.push_back(Value::makeString(receiver));
		for (auto& a : args) all.push_back(a);
	}
	const std::vector<Value>& A = receiver.empty() ? args : all;

	auto requireStr = [&](size_t i, const char* what) -> std::string {
		if (i >= A.size() || !A[i].isString()) {
			error(line, std::string(what) + ": arg " + std::to_string(i) + " must be a string/identifier");
			return {};
		}
		return A[i].asString();
	};
	auto requireNum = [&](size_t i, const char* what) -> double {
		if (i >= A.size() || !A[i].isNumber()) {
			error(line, std::string(what) + ": arg " + std::to_string(i) + " must be a number");
			return 0.0;
		}
		return A[i].asDouble();
	};

	// Helper: bump the op counter and fire the progress callback at the
	// granularity boundary. Defined before the dispatch so each branch can
	// just call `tick()` after its successful Building::* call.
	auto tick = [&]() {
		++m_opsDone;
		if (m_progress && (m_opsDone % PROGRESS_GRANULARITY == 0)) {
			m_progress(m_opsDone, m_opsTotal);
		}
	};

	if (name == "obj") {
		// args: name, type, x, y, z, w, h, d   (8 total)
		if (A.size() != 8) { error(line, "obj: expected 8 args"); return; }
		std::string nm = requireStr(0, "obj");
		std::string ty = requireStr(1, "obj");
		float x = (float)requireNum(2, "obj"), y = (float)requireNum(3, "obj"), z = (float)requireNum(4, "obj");
		float w = (float)requireNum(5, "obj"), h = (float)requireNum(6, "obj"), d = (float)requireNum(7, "obj");
		if (m_failed) return;
		m_bldg->createBox(nm, ty, x, y, z, w, h, d);
		tick();
		return;
	}
	if (name == "makeGroup") {
		if (A.size() != 1) { error(line, "makeGroup: expected 1 arg"); return; }
		std::string nm = requireStr(0, "makeGroup"); if (m_failed) return;
		m_bldg->makeGroup(nm);
		tick();
		return;
	}
	if (name == "insert") {
		// receiver.insert(member): args = [group, member]
		if (A.size() != 2) { error(line, "insert: expected 1 arg (with receiver)"); return; }
		std::string g = requireStr(0, "insert");
		std::string m = requireStr(1, "insert"); if (m_failed) return;
		m_bldg->groupInsert(g, m);
		tick();
		return;
	}
	if (name == "setName") {
		if (A.size() != 3) { error(line, "setName: expected 3 args"); return; }
		std::string oldN = requireStr(0, "setName"), bn = requireStr(1, "setName"), fn = requireStr(2, "setName");
		if (m_failed) return;
		m_bldg->setName(oldN, bn, fn);
		tick();
		return;
	}
	if (name == "setTexture") {
		// setTexture(group, block, face, textureName). 4 args, mirrors
		// setColor's per-face addressing. The texture name is looked up
		// against the procedural textures generated by tools/gen_textures.py
		// (e.g. "wall_brick_red", "window_grid_3x3").
		if (A.size() != 4) { error(line, "setTexture: expected (group, block, face, textureName)"); return; }
		std::string g = requireStr(0, "setTexture");
		std::string b = requireStr(1, "setTexture");
		std::string f = requireStr(2, "setTexture");
		std::string t = requireStr(3, "setTexture");
		if (m_failed) return;
		m_bldg->setTexture(g, b, f, t);
		tick();
		return;
	}
	if (name == "setColor") {
		if (A.size() != 6) { error(line, "setColor: expected 6 args"); return; }
		std::string g = requireStr(0, "setColor"), b = requireStr(1, "setColor"), f = requireStr(2, "setColor");
		float r = (float)requireNum(3, "setColor"), gv = (float)requireNum(4, "setColor"), bv = (float)requireNum(5, "setColor");
		if (m_failed) return;
		m_bldg->setColor(g, b, f, r, gv, bv);
		tick();
		return;
	}
	if (name == "surfaceSplit") {
		// Always called via tuple-assign: (n1, n2) = surfaceSplit(group, block, face, axis, pct)
		// gives A = [n1, n2, group, block, face, axis, pct]   (7 args, 7-arg overload)
		if (A.size() != 7) {
			error(line, "surfaceSplit: expected (name1, name2) = surfaceSplit(group, block, face, axis, pct)");
			return;
		}
		std::string n1 = requireStr(0, "surfaceSplit"), n2 = requireStr(1, "surfaceSplit");
		std::string g  = requireStr(2, "surfaceSplit"), b  = requireStr(3, "surfaceSplit");
		std::string f  = requireStr(4, "surfaceSplit"), ax = requireStr(5, "surfaceSplit");
		float pct = (float)requireNum(6, "surfaceSplit");
		if (m_failed) return;
		m_bldg->surfaceSplit(n1, n2, g, b, f, ax, pct);
		tick();
		return;
	}
	// ---- Shape-grammar implicit-context builtins ----
	if (name == "useGroup") {
		if (A.size() != 1) { error(line, "useGroup: expected 1 arg"); return; }
		std::string g = requireStr(0, "useGroup"); if (m_failed) return;
		m_currentShape.group = g;
		return;
	}
	if (name == "color") {
		// color([r, g, b]). Applies to current shape (group, block, face).
		if (A.size() != 1 || !A[0].isArray() || A[0].arr.size() != 3) {
			error(line, "color: expected single [r, g, b] array");
			return;
		}
		float r = (float)A[0].arr[0].asDouble();
		float g = (float)A[0].arr[1].asDouble();
		float b = (float)A[0].arr[2].asDouble();
		m_bldg->setColor(m_currentShape.group, m_currentShape.block,
		                 m_currentShape.face, r, g, b);
		tick();
		return;
	}
	if (name == "texture") {
		// Shape-grammar implicit-context variant: applies to the current
		// shape (group, block, face) on the stack. The face that was
		// most recently set by an enclosing rule's split() ChildRule
		// dispatch is what receives the texture.
		if (A.size() != 1) { error(line, "texture: expected 1 arg"); return; }
		std::string t = requireStr(0, "texture"); if (m_failed) return;
		m_bldg->setTexture(m_currentShape.group, m_currentShape.block,
		                   m_currentShape.face, t);
		tick();
		return;
	}

	// Builtin lookup miss → try rule top-level call, then user-defined fn.
	// Receiver-style calls (tower.insert(x)) only fall through to fn.
	if (receiver.empty() && tryCallRuleTopLevel(name, args, line)) {
		return;
	}
	if (receiver.empty() && tryCallUserFn(name, args, line)) {
		return;
	}
	error(line, "unknown statement call: " + (receiver.empty() ? name : receiver + "." + name));
}

// ---------- Shape-grammar dispatchers -----------------------------------

bool Interpreter::tryCallRuleTopLevel(const std::string& name,
                                       const std::vector<Value>& args,
                                       int line) {
	auto it = m_rules.find(name);
	if (it == m_rules.end()) return false;
	RuleDefStmt* rule = it->second;
	const int userArity = (int)rule->params.size();
	// Two valid call forms:
	//   - Top-level: userArity + 3 args (user params + block + face + axis).
	//     Sets the shape from the trailing 3 args, runs the body, restores.
	//   - Inline-from-rule-body: userArity args (user params only). Shape
	//     is inherited from caller, no push/pop. Lets a rule body invoke
	//     another rule "as-is" without re-passing block/face/axis.
	const bool hasShapeArgs = ((int)args.size() == userArity + 3);
	const bool inheritShape = ((int)args.size() == userArity);
	if (!hasShapeArgs && !inheritShape) {
		std::ostringstream os;
		os << name << ": rule call expects " << userArity << " (inherit shape) or "
		   << (userArity + 3) << " args (user + block + face + axis), got "
		   << args.size();
		error(line, os.str());
		return true;
	}
	Shape saved = m_currentShape;
	if (hasShapeArgs) {
		m_currentShape.block = args[userArity].asString();
		m_currentShape.face  = args[userArity + 1].asString();
		m_currentShape.axis  = args[userArity + 2].asString();
	}
	pushScope();
	for (int i = 0; i < userArity; ++i) {
		m_scopes.back()[rule->params[i]] = args[i];
	}
	for (auto& s : rule->body->stmts) {
		if (m_failed) break;
		exec(s.get());
	}
	popScope();
	if (hasShapeArgs) m_currentShape = saved;
	return true;
}

void Interpreter::invokeRuleFromSplit(RuleDefStmt* rule,
                                       const Value* indexArg,
                                       int line) {
	const int userArity = (int)rule->params.size();
	const int provided = indexArg ? 1 : 0;
	if (userArity != provided) {
		error(line, rule->name + ": split provided " + std::to_string(provided) +
		            " arg(s) but rule expects " + std::to_string(userArity));
		return;
	}
	pushScope();
	if (indexArg && userArity > 0) {
		m_scopes.back()[rule->params[0]] = *indexArg;
	}
	for (auto& s : rule->body->stmts) {
		if (m_failed) break;
		exec(s.get());
	}
	popScope();
}

void Interpreter::execSplit(SplitStmt* s) {
	Value axisV = eval(s->axis.get());
	if (m_failed) return;
	Value pctsV = eval(s->pcts.get());
	if (m_failed) return;
	if (!axisV.isString()) {
		error(s->line, "split: axis must evaluate to string (e.g. Y, X, Z, faceAxis())");
		return;
	}
	if (!pctsV.isArray()) {
		error(s->line, "split: pcts must evaluate to array of numbers");
		return;
	}
	auto rIt = m_rules.find(s->childRule);
	if (rIt == m_rules.end()) {
		error(s->line, "split: unknown child rule '" + s->childRule + "'");
		return;
	}
	RuleDefStmt* rule = rIt->second;

	// Delegate the chained-surfaceSplit work to the multiSplit builtin so
	// progress accounting and name generation stay in one place.
	std::vector<Value> msArgs;
	msArgs.push_back(Value::makeString(m_currentShape.group));
	msArgs.push_back(Value::makeString(m_currentShape.block));
	msArgs.push_back(Value::makeString(m_currentShape.face));
	msArgs.push_back(axisV);
	msArgs.push_back(pctsV);
	Value piecesV = callBuiltinExpr("multiSplit", msArgs, s->line);
	if (m_failed) return;
	if (!piecesV.isArray()) {
		error(s->line, "split: multiSplit didn't return array (internal)");
		return;
	}

	// For each piece: the shape's block/group/axis are inherited from the
	// parent (axis = the face's room-split axis, invariant through splits
	// since splitting along Y inside Floor doesn't change the face orientation).
	// Only the `face` field updates per piece.
	const std::string savedFace = m_currentShape.face;
	for (size_t i = 0; i < piecesV.arr.size(); ++i) {
		m_currentShape.face = piecesV.arr[i].asString();
		if (s->passIndex) {
			Value idx = Value::makeInt((int64_t)i);
			invokeRuleFromSplit(rule, &idx, s->line);
		} else {
			invokeRuleFromSplit(rule, nullptr, s->line);
		}
		if (m_failed) break;
	}
	m_currentShape.face = savedFace;
}

} // namespace edifice
