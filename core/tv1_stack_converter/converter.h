// converter.h - TV1 phu trach. Chuyen doi bieu thuc (thuat toan Shunting-yard).
#ifndef CONVERTER_H
#define CONVERTER_H

#include "token.h"

// Do uu tien: ^ (cao nhat) > dau am mot ngoi > * / % > + -
int precedence(const Token& op);

// ^ ket hop phai, cac toan tu con lai ket hop trai.
bool isRightAssociative(const Token& op);

// Trung to -> hau to. Tra ve false neu danh sach token khong hop le.
bool infixToPostfix(const TokenList& infix, TokenList& postfix);

// Trung to -> tien to.
bool infixToPrefix(const TokenList& infix, TokenList& prefix);

#endif
