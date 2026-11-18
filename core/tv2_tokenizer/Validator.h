// validator.h - Kiem tra cu phap tren TokenList (TV2)
#ifndef VALIDATOR_H
#define VALIDATOR_H

#include "token.h"
#include "syntax_error.h"

bool isKnownFunction(const std::string& name);
bool validateTokens(const TokenList& list, int endPos, SyntaxError& err);

bool parseAndValidate(const std::string& expr, TokenList& tokens,
                      std::string& assignTarget, SyntaxError& err);

void printSyntaxError(const std::string& expr, const SyntaxError& err);

#endif