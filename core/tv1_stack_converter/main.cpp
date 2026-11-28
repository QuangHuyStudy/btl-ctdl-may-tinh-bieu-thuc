 #include <iostream>
#include <string>
#include <limits>
#include <cctype>
#include <cmath>
#include "stack.h"
#include "token.h"
#include "tokenizer.h"
#include "syntax_checker.h"
#include "converter.h"
#include "evaluator.h"
#include "expr_tree.h"
#include "HashTable.h"

void printTokens(const TokenList& tokens) {
    for (int i = 0; i < tokens.size; i++) {
        const Token& t = tokens.items[i];

        if (t.type == TOK_OPERATOR && t.unary)
            std::cout << (t.text == "-" ? "neg" : "pos");
        else
            std::cout << t.text;

        std::cout << " ";
    }
    std::cout << "\n";
}

bool validVariableName(const std::string& name) {
    if (name.empty()) return false;

    if (!std::isalpha(static_cast<unsigned char>(name[0]))
        && name[0] != '_')
        return false;

    for (char c : name) {
        if (!std::isalnum(static_cast<unsigned char>(c))
            && c != '_')
            return false;
    }

    std::string lowerName;
    for (unsigned char c : name) {
        lowerName += static_cast<char>(std::tolower(c));
    }

    return lowerName != "sqrt" && lowerName != "abs"
        && lowerName != "sin" && lowerName != "cos"
        && lowerName != "tan" && lowerName != "cot"
        && lowerName != "ln" && lowerName != "log"
        && lowerName != "exp";
}

void processExpression(const HashTable& vars) {
    std::string s, errMsg;
    int errPos = 0;
    double value = 0;

    TokenList tokens{}, postfix{}, prefix{};

    std::cout << "Nhap bieu thuc: ";
    std::getline(std::cin, s);

    if (!tokenize(s, tokens, errPos, errMsg)) {
        std::cout << "Loi tai vi tri " << errPos
                  << ": " << errMsg << "\n";
        return;
    }

    if (!checkSyntax(tokens, errPos, errMsg)) {
        std::cout << "Loi cu phap tai vi tri "
                  << errPos << ": " << errMsg << "\n";
        tlDestroy(tokens);
        return;
    }

    if (!infixToPostfix(tokens, postfix)) {
        std::cout << "Khong the chuyen sang hau to.\n";
        tlDestroy(tokens);
        return;
    }

    if (!infixToPrefix(tokens, prefix)) {
        std::cout << "Khong the chuyen sang tien to.\n";
        tlDestroy(tokens);
        tlDestroy(postfix);
        tlDestroy(prefix);
        return;
    }

    std::cout << "\nTrung to: " << s << "\n";

    std::cout << "Hau to: ";
    printTokens(postfix);

    std::cout << "Tien to: ";
