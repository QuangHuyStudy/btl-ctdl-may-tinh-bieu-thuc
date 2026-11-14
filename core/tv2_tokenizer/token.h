// token.h - TV2 phu trach. CA NHOM DUNG CHUNG, khong tu y sua (bao TV2/nhom truong).
#ifndef TOKEN_H
#define TOKEN_H

#include <string>

enum TokenType {
    TOK_NUMBER,    // so thuc, vd 3.14
    TOK_VARIABLE,  // ten bien, vd x
    TOK_OPERATOR,  // + - * / % ^
    TOK_FUNCTION,  // sqrt, abs, sin, cos
    TOK_LPAREN,    // (
    TOK_RPAREN     // )
};

struct Token {
    TokenType type;
    double value;       // dung khi type == TOK_NUMBER
    std::string text;   // ten bien/ham hoac ky hieu toan tu
    int position;       // vi tri trong chuoi goc (de bao loi)
    bool unary;         // true neu la dau am mot ngoi
};

// Danh sach token tu cai dat (mang dong), KHONG dung std::vector.
struct TokenList {
    Token* items;
    int size;
    int capacity;
};

void tlInit(TokenList& l);                       // khoi tao danh sach rong
void tlAppend(TokenList& l, const Token& t);     // them token vao cuoi (tu tang capacity)
void tlDestroy(TokenList& l);                    // giai phong bo nho

#endif
