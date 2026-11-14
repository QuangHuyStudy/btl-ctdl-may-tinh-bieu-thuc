// tokenizer.h - TV2 phu trach.
#ifndef TOKENIZER_H
#define TOKENIZER_H

#include <string>
#include "token.h"

// Tach chuoi bieu thuc thanh danh sach token.
// Tra ve true neu thanh cong. Neu that bai: errPos = vi tri loi, errMsg = mo ta.
// Luu y: phan biet '-' mot ngoi (dau bieu thuc, sau '(' hoac sau toan tu khac)
// voi '-' hai ngoi, danh dau token.unary = true cho truong hop mot ngoi.
bool tokenize(const std::string& s, TokenList& out, int& errPos, std::string& errMsg);

#endif
