#include "syntax_checker.h"

bool checkSyntax(const TokenList& tokens, int& errPos, std::string& errMsg) {
    int n = tokens.size;
    if (n == 0) {
        errPos = 0;
        errMsg = "Danh sach token rong";
        return false;
    }

    int* stack = new int[n + 1];
    int top = -1;

    for (int i = 0; i < n; i++) {
        if (tokens.items[i].type == TOK_LPAREN) {
            stack[++top] = tokens.items[i].position;
        } else if (tokens.items[i].type == TOK_RPAREN) {
            if (top < 0) {
                errPos = tokens.items[i].position;
                errMsg = "Thua dau ngoac dong ')'";
                delete[] stack;
                return false;
            }
            top--;
        }
    }

    if (top >= 0) {
        errPos = stack[top];
        errMsg = "Thieu dau ngoac dong ')' cho '('";
        delete[] stack;
        return false;
    }
    delete[] stack;

    if (tokens.items[0].type == TOK_OPERATOR && !tokens.items[0].unary) {
        errPos = tokens.items[0].position;
        errMsg = "Toan tu hai ngoi o dau bieu thuc: '" + tokens.items[0].text + "'";
        return false;
    }

    Token last = tokens.items[n - 1];
    if (last.type == TOK_OPERATOR) {
        errPos = last.position;
        errMsg = "Thieu toan hang o cuoi bieu thuc";
        return false;
    }
    if (last.type == TOK_FUNCTION) {
        errPos = last.position;
        errMsg = "Ham o cuoi bieu thuc thieu tham so";
        return false;
    }

    for (int i = 0; i < n - 1; i++) {
        Token t1 = tokens.items[i];
        Token t2 = tokens.items[i + 1];

        if (t1.type == TOK_LPAREN && t2.type == TOK_RPAREN) {
            errPos = t2.position;
            errMsg = "Cap ngoac rong '()'";
            return false;
        }

        if (t1.type == TOK_OPERATOR) {
            if (t2.type == TOK_OPERATOR && !t2.unary) {
                errPos = t2.position;
                errMsg = "Hai toan tu hai ngoi lien nhau: '" + t1.text + "' va '" + t2.text + "'";
                return false;
            }
            if (t2.type == TOK_RPAREN) {
                errPos = t1.position;
                errMsg = "Toan tu thieu toan hang phai truoc ')'";
                return false;
            }
        }

        if (t1.type == TOK_OPERATOR && t1.unary && t2.type == TOK_OPERATOR && t2.unary) {
            errPos = t2.position;
            errMsg = "Hai dau am mot ngoi lien nhau: '--'";
            return false;
        }

        if (t1.type == TOK_FUNCTION && t2.type != TOK_LPAREN) {
            errPos = t2.position;
            errMsg = "Ham '" + t1.text + "' phai theo sau boi dau ngoac mo '('";
            return false;
        }

        if (t1.type == TOK_LPAREN && t2.type == TOK_OPERATOR && !t2.unary) {
            errPos = t2.position;
            errMsg = "Toan tu hai ngoi ngay sau dau ngoac mo '('";
            return false;
        }

        bool t1OperandOrClose = (t1.type == TOK_NUMBER || t1.type == TOK_VARIABLE || t1.type == TOK_RPAREN);
        bool t2OperandOrOpen = (t2.type == TOK_NUMBER || t2.type == TOK_VARIABLE || t2.type == TOK_FUNCTION || t2.type == TOK_LPAREN);
        if (t1OperandOrClose && t2OperandOrOpen) {
            errPos = t2.position;
            errMsg = "Hai toan hang lien nhau (thieu toan tu)";
            return false;
        }
    }

    return true;
}
