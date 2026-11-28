#include "tokenizer.h"
#include <cctype>
#include <stdexcept>

static bool isFunc(const std::string& name) {
    std::string s = "";
    for (unsigned char c : name)
        s += static_cast<char>(std::tolower(c));
    return s == "sin" || s == "cos" || s == "tan" || s == "cot" ||
           s == "sqrt" || s == "abs" || s == "ln" || s == "log" || s == "exp";
}

bool tokenize(const std::string& s, TokenList& out, int& errPos, std::string& errMsg) {
    tlInit(out);
    int len = (int)s.length();
    int i = 0;

    while (i < len) {
        char ch = s[i];

        if (std::isspace(static_cast<unsigned char>(ch))) {
            i++;
            continue;
        }

        if (std::isdigit(static_cast<unsigned char>(ch)) ||
           (ch == '.' && i + 1 < len && std::isdigit(static_cast<unsigned char>(s[i + 1])))) {
            int start = i;
            std::string num = "";
            int dots = 0;

            while (i < len && (std::isdigit(static_cast<unsigned char>(s[i])) || s[i] == '.')) {
                if (s[i] == '.') {
                    dots++;
                    if (dots > 1) {
                        errPos = i;
                        errMsg = "So thuc co nhieu hon mot dau cham";
                        tlDestroy(out);
                        return false;
                    }
                }
                num += s[i++];
            }

            Token t;
            t.type = TOK_NUMBER;
            try {
                t.value = std::stod(num);
            } catch (const std::out_of_range&) {
                errPos = start;
                errMsg = "So vuot gioi han cho phep";
                tlDestroy(out);
                return false;
            } catch (const std::invalid_argument&) {
                errPos = start;
                errMsg = "So khong hop le";
                tlDestroy(out);
                return false;
            }
            t.text = num;
            t.position = start;
            t.unary = false;
            tlAppend(out, t);
            continue;
        }

        if (ch == '.') {
            errPos = i;
            errMsg = "Dau cham khong hop le";
            tlDestroy(out);
            return false;
        }

        if (std::isalpha(static_cast<unsigned char>(ch)) || ch == '_') {
            int start = i;
            std::string ident = "";
            while (i < len && (std::isalnum(static_cast<unsigned char>(s[i])) || s[i] == '_')) {
                ident += s[i++];
            }

            Token t;
            t.type = isFunc(ident) ? TOK_FUNCTION : TOK_VARIABLE;
            t.value = 0.0;
            t.text = ident;
            if (t.type == TOK_FUNCTION) {
                for (char& c : t.text) {
                    c = static_cast<char>(
                        std::tolower(static_cast<unsigned char>(c)));
                }
            }
            t.position = start;
            t.unary = false;
            tlAppend(out, t);
            continue;
        }

        if (ch == '(') {
            Token t;
            t.type = TOK_LPAREN;
            t.value = 0.0;
            t.text = "(";
            t.position = i++;
            t.unary = false;
            tlAppend(out, t);
            continue;
        }

        if (ch == ')') {
            Token t;
            t.type = TOK_RPAREN;
            t.value = 0.0;
            t.text = ")";
            t.position = i++;
            t.unary = false;
            tlAppend(out, t);
            continue;
        }

        if (ch == '-') {
            bool isUnary = false;
            if (out.size == 0) {
                isUnary = true;
            } else {
                TokenType pt = out.items[out.size - 1].type;
                if (pt == TOK_OPERATOR || pt == TOK_LPAREN) {
                    isUnary = true;
                }
            }

            Token t;
            t.type = TOK_OPERATOR;
            t.value = 0.0;
            t.text = "-";
            t.position = i++;
            t.unary = isUnary;
            tlAppend(out, t);
            continue;
        }

        if (ch == '+' || ch == '*' || ch == '/' || ch == '%' || ch == '^') {
            if (ch == '+') {
                bool isUnaryPlus = false;
                if (out.size == 0) {
                    isUnaryPlus = true;
                } else {
                    TokenType pt = out.items[out.size - 1].type;
                    if (pt == TOK_OPERATOR || pt == TOK_LPAREN) {
                        isUnaryPlus = true;
                    }
                }
                if (isUnaryPlus) {
                    i++;
                    continue;
                }
            }

            Token t;
            t.type = TOK_OPERATOR;
            t.value = 0.0;
            t.text = std::string(1, ch);
            t.position = i++;
            t.unary = false;
            tlAppend(out, t);
            continue;
        }

        errPos = i;
        errMsg = "Ky tu khong hop le: " + std::string(1, ch);
        tlDestroy(out);
        return false;
    }

    if (out.size == 0) {
        errPos = 0;
        errMsg = "Bieu thuc rong";
        tlDestroy(out);
        return false;
    }

    return true;
}
