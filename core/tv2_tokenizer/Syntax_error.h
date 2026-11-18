// syntax_error.h 
#ifndef SYNTAX_ERROR_H
#define SYNTAX_ERROR_H

#include <string>

enum ErrorCode {
    ERR_NONE = 0,
    ERR_EMPTY,             // bieu thuc rong
    ERR_INVALID_CHAR,      // ky tu la
    ERR_BAD_NUMBER,        // so sai dinh dang: 1.2.3, 5.
    ERR_MISSING_OPERATOR,  // hai toan hang lien nhau: "2 3", "2(3)", ")("
    ERR_MISSING_OPERAND,   // toan tu thieu toan hang: "5 +", "(+3)", "()"
    ERR_DOUBLE_OPERATOR,   // hai toan tu lien nhau: "2 + * 3"
    ERR_UNMATCHED_CLOSE,   // ')' thua
    ERR_UNMATCHED_OPEN,    // '(' thieu ')'
    ERR_BAD_ASSIGN,        // '=' sai cho
    ERR_UNKNOWN_FUNC       // ham khong ho tro
};

struct SyntaxError {
    ErrorCode code;
    int pos;             
    std::string message;
};

void clearError(SyntaxError& e);
void setError(SyntaxError& e, ErrorCode code, int pos, const std::string& msg);
const char* errorCodeName(ErrorCode c);

#endif