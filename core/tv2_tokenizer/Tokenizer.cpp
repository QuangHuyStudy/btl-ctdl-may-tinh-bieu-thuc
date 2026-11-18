#include "tokenizer.h"
#include <cctype>
#include <cstdlib>
#include <cstdio>

static bool isDigit(char c)   { return c >= '0' && c <= '9'; }
static bool isIdStart(char c) { return std::isalpha((unsigned char)c) || c == '_'; }
static bool isIdChar(char c)  { return std::isalnum((unsigned char)c) || c == '_'; }

static bool minusIsUnary(const TokenList& l) {
    if (l.size == 0) return true;
    TokenType t = l.items[l.size - 1].type;
    return t == TOK_LPAREN || t == TOK_OPERATOR;
}

bool tokenize(const std::string& s, TokenList& out, SyntaxError& err, int start) {
    tlInit(out);
    clearError(err);
    const int n = (int)s.size();
    int i = start;

    while (i < n) {
        char c = s[i];
        if (c == ' ' || c == '\t') { i++; continue; }

        Token t;
        t.type = TOK_NUMBER; t.value = 0; t.position = i; t.unary = false;

        if (isDigit(c) || c == '.') {
            // so thuc: digits ['.' digits]  hoac  '.' digits
            int j = i;
            while (j < n && isDigit(s[j])) j++;
            if (j < n && s[j] == '.') {
                int k = j + 1;
                if (k >= n || !isDigit(s[k])) {
                    setError(err, ERR_BAD_NUMBER, j, "So thuc sai dinh dang (sau dau '.' phai co chu so)");
                    tlDestroy(out); return false;
                }
                while (k < n && isDigit(s[k])) k++;
                j = k;
                if (j < n && s[j] == '.') {
                    setError(err, ERR_BAD_NUMBER, j, "So thuc sai dinh dang (co hai dau '.')");
                    tlDestroy(out); return false;
                }
            }
            t.type = TOK_NUMBER;
            t.text = s.substr(i, j - i);
            t.value = std::strtod(t.text.c_str(), NULL);
            i = j;
        }
        else if (isIdStart(c)) {
            int j = i;
            while (j < n && isIdChar(s[j])) j++;
            t.text = s.substr(i, j - i);
    
            int k = j;
            while (k < n && (s[k] == ' ' || s[k] == '\t')) k++;
            t.type = (k < n && s[k] == '(') ? TOK_FUNCTION : TOK_VARIABLE;
            i = j;
        }
        else if (c == '+' || c == '*' || c == '/' || c == '%' || c == '^') {
            t.type = TOK_OPERATOR; t.text = std::string(1, c); i++;
        }
        else if (c == '-') {
            t.type = TOK_OPERATOR; t.text = "-";
            t.unary = minusIsUnary(out);
            i++;
        }
        else if (c == '(') { t.type = TOK_LPAREN; t.text = "("; i++; }
        else if (c == ')') { t.type = TOK_RPAREN; t.text = ")"; i++; }
        else if (c == '=') {
            setError(err, ERR_BAD_ASSIGN, i, "Dau '=' sai vi tri (chi dung dang: bien = bieu_thuc)");
            tlDestroy(out); return false;
        }
        else {
            setError(err, ERR_INVALID_CHAR, i, std::string("Ky tu khong hop le: '") + c + "'");
            tlDestroy(out); return false;
        }
        tlAppend(out, t);
    }
    return true;
}

std::string tokenToString(const Token& t) {
    char buf[64];
    switch (t.type) {
        case TOK_NUMBER:   std::snprintf(buf, sizeof buf, "NUM(%g)", t.value); return buf;
        case TOK_VARIABLE: return "VAR(" + t.text + ")";
        case TOK_FUNCTION: return "FUNC(" + t.text + ")";
        case TOK_OPERATOR: return t.unary ? "NEG" : "OP(" + t.text + ")";
        case TOK_LPAREN:   return "(";
        case TOK_RPAREN:   return ")";
    }
    return "?";
}