// SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
#pragma once

// Captures the most recent Bison parse error in a global so connectParser
// can surface it to the editor / loading-flow caller. yyerror writes here
// instead of going straight to cerr.
//
// Reset hadError to false before calling yyparse(); after yyparse() returns,
// check hadError and read line / msg if true.

#include <string>

namespace edifice {

struct ParseError {
	bool hadError = false;
	int line = 0;
	std::string msg;
};

extern ParseError g_parseError;

} // namespace edifice
