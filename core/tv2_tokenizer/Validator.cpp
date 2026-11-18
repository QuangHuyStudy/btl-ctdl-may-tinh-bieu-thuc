#include "validator.h"
#include "tokenizer.h"
#include <iostream>
#include <cctype>

bool isKnownFunction(const std::string& name) {
    static const char* kFuncs[] = { "sin", "cos", "tan", "sqrt", "abs", "ln", "log", "exp" };
    for (unsigned i = 0; i < sizeof(kFuncs) / sizeof(kFuncs[0]); i++)
        if (name == kFuncs[i]) return true;
    return false;
}
bool validateTokens(const TokenList& list, int endPos, SyntaxError& err) {
    clearError(err);
    if (list.size == 0) {
        setError(err, ERR_EMPTY, 0, "Bieu thuc rong");
        return false;
    }

    int* open = new int[list.size]; 
    int depth = 0;
    bool expectOperand = true;
    bool ok = true;

    for (int i = 0; ok && i < list.size; i++) {
        const Token& t = list.items[i];
        switch (t.type) {
            case TOK_NUMBER:
            case TOK_VARIABLE:
                if (!expectOperand) {
                    setError(err, ERR_MISSING_OPERATOR, t.position, "Thieu toan tu giua hai toan hang");
                    ok = false;
                } else expectOperand = false;
                break;

            case TOK_FUNCTION:
                if (!expectOperand) {
                    setError(err, ERR_MISSING_OPERATOR, t.position, "Thieu toan tu truoc ham '" + t.text + "'");
                    ok = false;
                } else if (!isKnownFunction(t.text)) {
                    setError(err, ERR_UNKNOWN_FUNC, t.position, "Ham khong duoc ho tro: '" + t.text + "'");
                    ok = false;
                }
                break;

            case TOK_LPAREN:
                if (!expectOperand) {
                    setError(err, ERR_MISSING_OPERATOR, t.position, "Thieu toan tu truoc '('");
                    ok = false;
                } else open[depth++] = i;
                break;

            case TOK_RPAREN:
                if (depth == 0) {
                    setError(err, ERR_UNMATCHED_CLOSE, t.position, "Dau ')' thua, khong co '(' tuong ung");
                    ok = false;
                } else if (expectOperand) {
                    setError(err, ERR_MISSING_OPERAND, t.position, "Thieu toan hang truoc ')'");
                    ok = false;
                } else { depth--; expectOperand = false; }
                break;

            case TOK_OPERATOR:
                if (t.unary) break; 
                if (expectOperand) {
                    if (i > 0 && list.items[i - 1].type == TOK_OPERATOR)
                        setError(err, ERR_DOUBLE_OPERATOR, t.position,
                                 "Hai toan tu lien nhau, toan tu '" + t.text + "' khong hop le o day");
                    else
                        setError(err, ERR_MISSING_OPERAND, t.position,
                                 "Thieu toan hang truoc toan tu '" + t.text + "'");
                    ok = false;
                } else expectOperand = true;
                break;
        }
    }

    if (ok && expectOperand) {
        setError(err, ERR_MISSING_OPERAND, endPos, "Bieu thuc ket thuc thieu toan hang");
        ok = false;
    }
    if (ok && depth > 0) { 
        setError(err, ERR_UNMATCHED_OPEN, list.items[open[depth - 1]].position,
                 "Dau '(' thieu ')' tuong ung");
        ok = false;
    }
    delete[] open;
    return ok;
}

bool parseAndValidate(const std::string& expr, TokenList& tokens,
                      std::string& assignTarget, SyntaxError& err) {
    assignTarget = "";
    const int n = (int)expr.size();

    int endPos = n;
    while (endPos > 0 && (expr[endPos - 1] == ' ' || expr[endPos - 1] == '\t')) endPos--;


    int start = 0;
    int i = 0;
    while (i < n && (expr[i] == ' ' || expr[i] == '\t')) i++;
    if (i < n && (std::isalpha((unsigned char)expr[i]) || expr[i] == '_')) {
        int j = i;
        while (j < n && (std::isalnum((unsigned char)expr[j]) || expr[j] == '_')) j++;
        int k = j;
        while (k < n && (expr[k] == ' ' || expr[k] == '\t')) k++;
        if (k < n && expr[k] == '=') {
            std::string name = expr.substr(i, j - i);
            if (isKnownFunction(name)) {
                clearError(err);
                setError(err, ERR_BAD_ASSIGN, i, "Khong the gan cho ten ham '" + name + "'");
                tlInit(tokens);
                return false;
            }
            assignTarget = name;
            start = k + 1;
        }
    }

    if (!tokenize(expr, tokens, err, start)) { assignTarget = ""; return false; }

    if (tokens.size == 0 && !assignTarget.empty()) {   // "x =" khong co ve phai
        setError(err, ERR_MISSING_OPERAND, endPos, "Thieu bieu thuc sau dau '='");
        tlDestroy(tokens); assignTarget = ""; return false;
    }
    if (!validateTokens(tokens, endPos, err)) { tlDestroy(tokens); assignTarget = ""; return false; }
    return true;
}

void printSyntaxError(const std::string& expr, const SyntaxError& err) {
    std::cout << "  " << expr << "\n  ";
    for (int i = 0; i < err.pos; i++) std::cout << ' ';
    std::cout << "^\n  Loi tai vi tri " << (err.pos + 1) << ": " << err.message << "\n";
}