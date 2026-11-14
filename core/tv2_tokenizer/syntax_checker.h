// syntax_checker.h - TV2 phu trach.
#ifndef SYNTAX_CHECKER_H
#define SYNTAX_CHECKER_H

#include <string>
#include "token.h"

// Kiem tra cu phap tren danh sach token:
//  - ngoac can bang (dung ngan xep cua TV1, file stack.h)
//  - thieu toan hang, hai toan tu lien nhau, hai toan hang lien nhau, ngoac rong ()
// Tra ve true neu hop le. Neu sai: errPos = vi tri loi, errMsg = mo ta.
bool checkSyntax(const TokenList& tokens, int& errPos, std::string& errMsg);

#endif
