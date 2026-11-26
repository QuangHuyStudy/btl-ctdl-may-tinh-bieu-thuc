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
        return;
    }

    std::cout << "\nTrung to: " << s << "\n";

    std::cout << "Hau to: ";
    printTokens(postfix);

    std::cout << "Tien to: ";
    printTokens(prefix);

    if (evalPostfix(postfix, vars, value, errMsg)) {
        std::cout << "Ket qua: " << value << "\n";
    } else {
        std::cout << "Loi tinh toan: " << errMsg << "\n";
    }

    ExprNode* root = buildTree(postfix);

    if (root != nullptr) {
        std::cout << "\n===== CAY BIEU THUC =====\n";

        printByLevel(root);

        std::cout << "\nNLR: "
                  << traverseNLR(root) << "\n";

        std::cout << "LNR: "
                  << traverseLNR(root) << "\n";

        std::cout << "LRN: "
                  << traverseLRN(root) << "\n";

        std::cout << "So nut: "
                  << countNodes(root) << "\n";

        std::cout << "Chieu cao: "
                  << treeHeight(root) << "\n";

        destroyTree(root);
    } else {
        std::cout << "Khong the dung cay bieu thuc.\n";
    }

    tlDestroy(tokens);
    tlDestroy(postfix);
    tlDestroy(prefix);
}

void assignVariable(HashTable& vars) {
    std::string name;
    double value;

    std::cout << "Nhap ten bien: ";
    std::cin >> name;

    if (!validVariableName(name)) {
        std::cout << "Ten bien khong hop le.\n";
        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(), '\n');
        return;
    }

    std::cout << "Nhap gia tri: ";

    if (!(std::cin >> value) || !std::isfinite(value)) {
        std::cout << "Gia tri khong hop le.\n";
        std::cin.clear();
        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(), '\n');
        return;
    }

    std::cin.ignore(
        std::numeric_limits<std::streamsize>::max(), '\n');

    vars.set(name, value);

    std::cout << "Da gan " << name
              << " = " << value << "\n";
}

int main() {
    HashTable vars;

    if (!vars.loadFromFile("data/variables.txt")) {
        std::cout << "Khong doc duoc tep du lieu bien.\n";
    }

    int choice = -1;

    while (choice != 0) {
        std::cout << "\n===== MAY TINH BIEU THUC =====\n"
                  << "1. Nhap bieu thuc va tinh\n"
                  << "2. Gan bien\n"
                  << "3. Xem cac bien\n"
                  << "4. Xoa bien\n"
                  << "0. Thoat\n"
                  << "Chon: ";

        if (!(std::cin >> choice)) {
            if (std::cin.eof()) break;

            std::cin.clear();
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n');

            std::cout << "Lua chon khong hop le.\n";
            continue;
        }

        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(), '\n');

        switch (choice) {
        case 1:
            processExpression(vars);
            break;

        case 2:
            assignVariable(vars);
            break;

        case 3:
            vars.print();
            break;

        case 4: {
            std::string name;

            std::cout << "Nhap ten bien can xoa: ";
            std::getline(std::cin, name);

            if (vars.remove(name))
                std::cout << "Da xoa bien.\n";
            else
                std::cout << "Khong tim thay bien.\n";

            break;
        }

        case 0:
            break;

        default:
            std::cout << "Lua chon khong hop le.\n";
        }
    }

    if (vars.saveToFile("data/variables.txt"))
        std::cout << "Da luu du lieu bien.\n";
    else
        std::cout << "Loi khi luu du lieu bien.\n";

    std::cout << "Ket thuc chuong trinh.\n";

    return 0;
}
