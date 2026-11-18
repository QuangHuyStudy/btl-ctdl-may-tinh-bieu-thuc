// tokenizer.h - Tach chuoi bieu thuc thanh TokenList 
#ifndef TOKENIZER_H
#define TOKENIZER_H

#include "token.h"
#include "syntax_error.h"

bool tokenize(const std::string& s, TokenList& out, SyntaxError& err, int start = 0);

std::string tokenToString(const Token& t);

#endif