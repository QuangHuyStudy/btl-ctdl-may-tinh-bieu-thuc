// test_tv2.cpp - Kiem thu Tokenizer + Validator (TV2). Chay: ./test_tv2  hoac  ./test_tv2 bench
#include <iostream>
#include <cstring>
#include <chrono>
#include "tokenizer.h"
#include "validator.h"
#ifdef _WIN32
#include <windows.h>
#endif

struct TestCase { const char* expr; bool ok; ErrorCode code; int pos; const char* group; };

static const TestCase kTests[] = {
    // --- Binh thuong ---
    {"3 + 4 * 2",          true,  ERR_NONE, -1, "binh thuong"},
    {"(1 + 2) * 3",        true,  ERR_NONE, -1, "binh thuong"},
    {"-5 + 3",             true,  ERR_NONE, -1, "binh thuong"},
    {"2 ^ -3",             true,  ERR_NONE, -1, "binh thuong"},
    {"2 * -(3 + 1)",       true,  ERR_NONE, -1, "binh thuong"},
    {"sin(x) + cos(0.5)",  true,  ERR_NONE, -1, "binh thuong"},
    {"x = 3 + 4",          true,  ERR_NONE, -1, "binh thuong"},
    {"  12.5   /  2.5  ",  true,  ERR_NONE, -1, "binh thuong"},
    {"-(-3)",              true,  ERR_NONE, -1, "binh thuong"},
    {"sqrt(abs(-16))",     true,  ERR_NONE, -1, "binh thuong"},
    {"a_1 + b2",           true,  ERR_NONE, -1, "binh thuong"},
    {"7 % 3",              true,  ERR_NONE, -1, "binh thuong"},
    // --- Bien ---
    {"5",                  true,  ERR_NONE, -1, "bien"},
    {"x",                  true,  ERR_NONE, -1, "bien"},
    {"-x",                 true,  ERR_NONE, -1, "bien"},
    {"(5)",                true,  ERR_NONE, -1, "bien"},
    {"((2))",              true,  ERR_NONE, -1, "bien"},
    {".5 + 1",             true,  ERR_NONE, -1, "bien"},
    {"2--3",               true,  ERR_NONE, -1, "bien"},
    {"x=5",                true,  ERR_NONE, -1, "bien"},
    // --- Sai ---
    {"",                   false, ERR_EMPTY, 0, "sai"},
    {"   ",                false, ERR_EMPTY, 0, "sai"},
    {"2 + * 3",            false, ERR_DOUBLE_OPERATOR, 4, "sai"},
    {"-*3",                false, ERR_DOUBLE_OPERATOR, 1, "sai"},
    {"5 +",                false, ERR_MISSING_OPERAND, 3, "sai"},
    {"* 3",                false, ERR_MISSING_OPERAND, 0, "sai"},
    {"()",                 false, ERR_MISSING_OPERAND, 1, "sai"},
    {"2 / (3 - )",         false, ERR_MISSING_OPERAND, 9, "sai"},
    {"(1 + 2",             false, ERR_UNMATCHED_OPEN, 0, "sai"},
    {"((1+2)",             false, ERR_UNMATCHED_OPEN, 0, "sai"},
    {"1 + (2 * (3",        false, ERR_UNMATCHED_OPEN, 9, "sai"},
    {"1 + 2)",             false, ERR_UNMATCHED_CLOSE, 5, "sai"},
    {"2 3",                false, ERR_MISSING_OPERATOR, 2, "sai"},
    {"2(3)",               false, ERR_MISSING_OPERATOR, 1, "sai"},
    {"(2 + 3) (4)",        false, ERR_MISSING_OPERATOR, 8, "sai"},
    {"2x",                 false, ERR_MISSING_OPERATOR, 1, "sai"},
    {"sin x",              false, ERR_MISSING_OPERATOR, 4, "sai"},
    {"2 $ 3",              false, ERR_INVALID_CHAR, 2, "sai"},
    {"1.2.3",              false, ERR_BAD_NUMBER, 3, "sai"},
    {"5.",                 false, ERR_BAD_NUMBER, 1, "sai"},
    {"foo(3)",             false, ERR_UNKNOWN_FUNC, 0, "sai"},
    {"= 5",                false, ERR_BAD_ASSIGN, 0, "sai"},
    {"5 = 3",              false, ERR_BAD_ASSIGN, 2, "sai"},
    {"x = y = 3",          false, ERR_BAD_ASSIGN, 6, "sai"},
    {"x =",                false, ERR_MISSING_OPERAND, 3, "sai"},
    {"sin = 3",            false, ERR_BAD_ASSIGN, 0, "sai"},
};
static const int kNumTests = (int)(sizeof(kTests) / sizeof(kTests[0]));

static void runTests() {
    int pass = 0;
    std::cout << "STT | Bieu thuc            | Mong doi                | Thuc te                 | KQ\n";
    for (int i = 0; i < kNumTests; i++) {
        const TestCase& tc = kTests[i];
        TokenList tl; SyntaxError err; std::string target;
        bool ok = parseAndValidate(tc.expr, tl, target, err);
        bool good = (ok == tc.ok) && (ok || (err.code == tc.code && err.pos == tc.pos));
        if (good) pass++;
        char exp[64], act[64];
        if (tc.ok) std::snprintf(exp, sizeof exp, "OK"); else std::snprintf(exp, sizeof exp, "%s@%d", errorCodeName(tc.code), tc.pos);
        if (ok)    std::snprintf(act, sizeof act, "OK"); else std::snprintf(act, sizeof act, "%s@%d", errorCodeName(err.code), err.pos);
        std::cout << (i + 1) << " | \"" << tc.expr << "\" | " << exp << " | " << act << " | " << (good ? "PASS" : "FAIL") << "\n";
        tlDestroy(tl);
    }
    std::cout << "\nTong: " << pass << "/" << kNumTests << " dat\n";
}

static void demo() {
    const char* samples[] = { "-2 ^ -x + sin(3.5)", "y = (a + b) * 2" };
    for (int s = 0; s < 2; s++) {
        TokenList tl; SyntaxError err; std::string target;
        std::cout << "\nTach token: " << samples[s] << "\n  ";
        if (parseAndValidate(samples[s], tl, target, err)) {
            if (!target.empty()) std::cout << "[gan cho " << target << "] ";
            for (int q = 0; q < tl.size; q++) std::cout << tokenToString(tl.items[q]) << " ";
            std::cout << "\n";
        }
        tlDestroy(tl);
    }
    const char* bad = "2 + * 3";
    TokenList tl; SyntaxError err; std::string target;
    std::cout << "\nMinh hoa bao loi:\n";
    if (!parseAndValidate(bad, tl, target, err)) printSyntaxError(bad, err);
}

static void bench() {
    using clk = std::chrono::steady_clock;
    int sizes[] = { 1000, 10000, 100000, 1000000, 10000000 };
    std::cout << "n(ky tu) | so token | tokenize (ms) | validate (ms)\n";
    for (int si = 0; si < 5; si++) {
        int n = sizes[si];
        std::string e = "1";
        while ((int)e.size() < n) e += "+(2.5*x)-3";
        int reps = 3;
        double tTok = 0, tVal = 0; int cnt = 0;
        for (int r = 0; r < reps; r++) {
            TokenList tl; SyntaxError err;
            auto a = clk::now();
            tokenize(e, tl, err);
            auto b = clk::now();
            bool ok = validateTokens(tl, (int)e.size(), err);
            auto c = clk::now();
            if (!ok) std::cout << "LOI bat ngo\n";
            cnt = tl.size;
            tTok += std::chrono::duration<double, std::milli>(b - a).count();
            tVal += std::chrono::duration<double, std::milli>(c - b).count();
            tlDestroy(tl);
        }
        std::cout << e.size() << " | " << cnt << " | " << tTok / reps << " | " << tVal / reps << "\n";
    }
}

int main(int argc, char** argv) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    if (argc > 1 && std::strcmp(argv[1], "bench") == 0) bench();
    else { runTests(); demo(); }
    return 0;
}