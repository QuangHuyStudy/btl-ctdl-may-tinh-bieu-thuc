#include <iostream>
#include <string>
#include <cmath>
#include "stack.h"
#include "converter.h"
#include "evaluator.h"

static Token num(double v) {
    Token t; t.type = TOK_NUMBER; t.value = v; t.text = std::to_string((int)v);
    t.position = 0; t.unary = false; return t;
}
static Token var(const std::string& s) {
    Token t; t.type = TOK_VARIABLE; t.value = 0; t.text = s; t.position = 0; t.unary = false; return t;
}
static Token op(const std::string& s, bool unary = false) {
    Token t; t.type = TOK_OPERATOR; t.value = 0; t.text = s; t.position = 0; t.unary = unary; return t;
}
static Token fn(const std::string& s) {
    Token t; t.type = TOK_FUNCTION; t.value = 0; t.text = s; t.position = 0; t.unary = false; return t;
}
static Token lp() { Token t; t.type = TOK_LPAREN; t.value = 0; t.text = "("; t.position = 0; t.unary = false; return t; }
static Token rp() { Token t; t.type = TOK_RPAREN; t.value = 0; t.text = ")"; t.position = 0; t.unary = false; return t; }

static std::string show(const TokenList& l) {
    std::string s;
    for (int i = 0; i < l.size; i++) {
        const Token& t = l.items[i];
        s += (t.type == TOK_OPERATOR && t.unary) ? "neg" : t.text;
        s += " ";
    }
    return s;
}

static void checkConvert(const std::string& name, const TokenList& in,
                         const std::string& expPost, const std::string& expPre) {
    TokenList post, pre;
    bool ok1 = infixToPostfix(in, post);
    bool ok2 = infixToPrefix(in, pre);
    std::string gotPost = ok1 ? show(post) : "(loi)";
    std::string gotPre = ok2 ? show(pre) : "(loi)";
    std::cout << name << "\n"
              << "  hau to : " << gotPost << (gotPost == expPost ? "  DUNG" : "  SAI, ky vong: " + expPost) << "\n"
              << "  tien to: " << gotPre << (gotPre == expPre ? "  DUNG" : "  SAI, ky vong: " + expPre) << "\n";
    if (ok1) tlDestroy(post);
    if (ok2) tlDestroy(pre);
}

static void checkEval(const std::string& name, const TokenList& postfix,
                      const HashTable& vars, bool expOk, double expValue) {
    double value;
    std::string err;
    bool ok = evalPostfix(postfix, vars, value, err);
    bool pass = (ok == expOk) && (!ok || std::fabs(value - expValue) < 1e-9);
    std::cout << name << " -> ";
    if (ok) std::cout << value; else std::cout << "loi: " << err;
    std::cout << (pass ? "  DUNG" : "  SAI") << "\n";
}

int main() {
    Stack<double> s;
    stackInit(s);
    stackPush(s, 1.0);
    stackPush(s, 2.0);
    double x;
    stackPop(s, x);
    std::cout << "Pop: " << x << " (ky vong 2)\n";
    stackDestroy(s);

    std::cout << "\n=== CHUYEN DOI ===\n";
    TokenList t;

    tlInit(t);
    tlAppend(t, lp()); tlAppend(t, num(3)); tlAppend(t, op("+")); tlAppend(t, num(4)); tlAppend(t, rp());
    tlAppend(t, op("*")); tlAppend(t, num(2));
    checkConvert("(3 + 4) * 2", t, "3 4 + 2 * ", "* + 3 4 2 ");
    tlDestroy(t);

    tlInit(t);
    tlAppend(t, num(10)); tlAppend(t, op("-")); tlAppend(t, num(4)); tlAppend(t, op("-")); tlAppend(t, num(3));
    checkConvert("10 - 4 - 3", t, "10 4 - 3 - ", "- - 10 4 3 ");
    tlDestroy(t);

    tlInit(t);
    tlAppend(t, num(2)); tlAppend(t, op("^")); tlAppend(t, num(3)); tlAppend(t, op("^")); tlAppend(t, num(2));
    checkConvert("2 ^ 3 ^ 2", t, "2 3 2 ^ ^ ", "^ 2 ^ 3 2 ");
    tlDestroy(t);

    tlInit(t);
    tlAppend(t, op("-", true)); tlAppend(t, num(2)); tlAppend(t, op("^")); tlAppend(t, num(2));
    checkConvert("-2 ^ 2", t, "2 2 ^ neg ", "neg ^ 2 2 ");
    tlDestroy(t);

    tlInit(t);
    tlAppend(t, num(2)); tlAppend(t, op("^")); tlAppend(t, op("-", true)); tlAppend(t, num(3));
    checkConvert("2 ^ -3", t, "2 3 neg ^ ", "^ 2 neg 3 ");
    tlDestroy(t);

    tlInit(t);
    tlAppend(t, fn("sqrt")); tlAppend(t, lp()); tlAppend(t, num(16)); tlAppend(t, rp());
    tlAppend(t, op("+")); tlAppend(t, var("x")); tlAppend(t, op("*")); tlAppend(t, num(2));
    checkConvert("sqrt(16) + x * 2", t, "16 sqrt x 2 * + ", "+ sqrt 16 * x 2 ");
    tlDestroy(t);

    tlInit(t);
    tlAppend(t, lp()); tlAppend(t, num(3)); tlAppend(t, op("+")); tlAppend(t, num(4));
    checkConvert("(3 + 4  [thieu ngoac dong]", t, "(loi)", "(loi)");
    tlDestroy(t);

    tlInit(t);
    tlAppend(t, num(3)); tlAppend(t, op("+")); tlAppend(t, num(4)); tlAppend(t, rp());
    checkConvert("3 + 4)  [thua ngoac dong]", t, "(loi)", "(loi)");
    tlDestroy(t);

    std::cout << "\n=== TINH GIA TRI ===\n";
    HashTable vars;

    tlInit(t);
    tlAppend(t, num(3)); tlAppend(t, num(4)); tlAppend(t, op("+")); tlAppend(t, num(2)); tlAppend(t, op("*"));
    checkEval("3 4 + 2 *", t, vars, true, 14);
    tlDestroy(t);

    tlInit(t);
    tlAppend(t, num(2)); tlAppend(t, num(3)); tlAppend(t, num(2)); tlAppend(t, op("^")); tlAppend(t, op("^"));
    checkEval("2 3 2 ^ ^", t, vars, true, 512);
    tlDestroy(t);

    tlInit(t);
    tlAppend(t, num(2)); tlAppend(t, num(2)); tlAppend(t, op("^")); tlAppend(t, op("-", true));
    checkEval("2 2 ^ neg", t, vars, true, -4);
    tlDestroy(t);

    tlInit(t);
    tlAppend(t, num(16)); tlAppend(t, fn("sqrt"));
    checkEval("16 sqrt", t, vars, true, 4);
    tlDestroy(t);

    tlInit(t);
    tlAppend(t, num(7)); tlAppend(t, num(3)); tlAppend(t, op("%"));
    checkEval("7 3 %", t, vars, true, 1);
    tlDestroy(t);

    tlInit(t);
    tlAppend(t, num(5)); tlAppend(t, num(0)); tlAppend(t, op("/"));
    checkEval("5 0 /   [chia cho 0]", t, vars, false, 0);
    tlDestroy(t);

    tlInit(t);
    tlAppend(t, num(3)); tlAppend(t, op("+"));
    checkEval("3 +   [thieu toan hang]", t, vars, false, 0);
    tlDestroy(t);

    tlInit(t);
    tlAppend(t, num(3)); tlAppend(t, num(4));
    checkEval("3 4   [thua toan hang]", t, vars, false, 0);
    tlDestroy(t);

    tlInit(t);
    tlAppend(t, num(-4)); tlAppend(t, fn("sqrt"));
    checkEval("-4 sqrt   [can so am]", t, vars, false, 0);
    tlDestroy(t);

    tlInit(t);
    tlAppend(t, var("zz")); tlAppend(t, num(2)); tlAppend(t, op("*"));
    checkEval("zz 2 *   [bien chua gan]", t, vars, false, 0);
    tlDestroy(t);

    vars.set("x", 10);

    tlInit(t);
    tlAppend(t, var("x"));
    tlAppend(t, num(2));
    tlAppend(t, op("*"));
    checkEval("x 2 *", t, vars, true, 20);
    tlDestroy(t);

    return 0;
}
