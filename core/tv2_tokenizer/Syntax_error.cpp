#include "syntax_error.h"

void clearError(SyntaxError& e) { e.code = ERR_NONE; e.pos = -1; e.message = ""; }

void setError(SyntaxError& e, ErrorCode code, int pos, const std::string& msg) {
    e.code = code; e.pos = pos; e.message = msg;
}

const char* errorCodeName(ErrorCode c) {
    switch (c) {
        case ERR_NONE:             return "OK";
        case ERR_EMPTY:            return "EMPTY";
        case ERR_INVALID_CHAR:     return "INVALID_CHAR";
        case ERR_BAD_NUMBER:       return "BAD_NUMBER";
        case ERR_MISSING_OPERATOR: return "MISSING_OPERATOR";
        case ERR_MISSING_OPERAND:  return "MISSING_OPERAND";
        case ERR_DOUBLE_OPERATOR:  return "DOUBLE_OPERATOR";
        case ERR_UNMATCHED_CLOSE:  return "UNMATCHED_CLOSE";
        case ERR_UNMATCHED_OPEN:   return "UNMATCHED_OPEN";
        case ERR_BAD_ASSIGN:       return "BAD_ASSIGN";
        case ERR_UNKNOWN_FUNC:     return "UNKNOWN_FUNC";
    }
    return "?";
}