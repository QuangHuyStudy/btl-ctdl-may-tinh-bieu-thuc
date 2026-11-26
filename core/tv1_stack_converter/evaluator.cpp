#include "evaluator.h"
#include "stack.h"
#include <cmath>

bool evalPostfix(const TokenList& postfix, const HashTable& vars,
                 double& result, std::string& errMsg) {
    errMsg = "";
    result = 0;
    Stack<double> st;
    stackInit(st);
    bool ok = true;

    for (int i = 0; i < postfix.size && ok; i++) {
        const Token& t = postfix.items[i];
        double a = 0, b = 0, r = 0;

        if (t.type == TOK_NUMBER) {
            stackPush(st, t.value);
        } else if (t.type == TOK_VARIABLE) {
            if (!vars.get(t.text, r)) {
                errMsg = "bien '" + t.text + "' chua duoc gan gia tri";
                ok = false;
            } else {
                stackPush(st, r);
            }
        } else if (t.type == TOK_FUNCTION || (t.type == TOK_OPERATOR && t.unary)) {
            if (!stackPop(st, a)) {
                errMsg = "thieu toan hang";
                ok = false;
            } else if (t.type == TOK_OPERATOR) {
                r = (t.text == "-") ? -a : a;
                stackPush(st, r);
            } else if (t.text == "sqrt") {
                if (a < 0) {
                    errMsg = "khong lay can bac hai cua so am";
                    ok = false;
                } else {
                    stackPush(st, std::sqrt(a));
                }
            } else if (t.text == "abs") {
                stackPush(st, std::fabs(a));
            } else if (t.text == "sin") {
                stackPush(st, std::sin(a));
            } else if (t.text == "cos") {
    stackPush(st, std::cos(a));
} else if (t.text == "tan") {
    if (std::fabs(std::cos(a)) < 1e-12) {
        errMsg = "tan khong xac dinh";
        ok = false;
    } else {
        stackPush(st, std::tan(a));
    }
} else if (t.text == "cot") {
    if (std::fabs(std::sin(a)) < 1e-12) {
        errMsg = "cot khong xac dinh";
        ok = false;
    } else {
        stackPush(st, std::cos(a) / std::sin(a));
    }
} else if (t.text == "ln") {
    if (a <= 0) {
        errMsg = "ln chi nhan so duong";
        ok = false;
    } else {
        stackPush(st, std::log(a));
    }
} else if (t.text == "log") {
    if (a <= 0) {
        errMsg = "log chi nhan so duong";
        ok = false;
    } else {
        stackPush(st, std::log10(a));
    }
} else if (t.text == "exp") {
    r = std::exp(a);
    if (!std::isfinite(r)) {
        errMsg = "ket qua vuot gioi han";
        ok = false;
    } else {
        stackPush(st, r);
    }
} else {
    errMsg = "ham '" + t.text + "' khong duoc ho tro";
    ok = false;
}
        } else if (t.type == TOK_OPERATOR) {
            if (!stackPop(st, b) || !stackPop(st, a)) {
                errMsg = "thieu toan hang";
                ok = false;
            } else {
                char c = t.text[0];
                if (c == '+') {
                    r = a + b;
                } else if (c == '-') {
                    r = a - b;
                } else if (c == '*') {
                    r = a * b;
                } else if (c == '/') {
                    if (b == 0) { errMsg = "chia cho 0"; ok = false; }
                    else r = a / b;
                } else if (c == '%') {
                    if (b == 0) { errMsg = "chia lay du cho 0"; ok = false; }
                    else r = std::fmod(a, b);
                } else if (c == '^') {
                    if (a == 0 && b < 0) { errMsg = "chia cho 0"; ok = false; }
                    else r = std::pow(a, b);
                } else {
                    errMsg = "toan tu '" + t.text + "' khong duoc ho tro";
                    ok = false;
                }
                if (ok && (std::isnan(r) || std::isinf(r))) {
                    errMsg = "ket qua khong xac dinh";
                    ok = false;
                }
                if (ok) stackPush(st, r);
            }
        } else {
            errMsg = "token khong hop le trong bieu thuc hau to";
            ok = false;
        }
    }

    if (ok) {
        if (st.size != 1) {
            errMsg = "bieu thuc khong hop le";
            ok = false;
        } else {
            stackPop(st, result);
        }
    }

    stackDestroy(st);
    return ok;
}
