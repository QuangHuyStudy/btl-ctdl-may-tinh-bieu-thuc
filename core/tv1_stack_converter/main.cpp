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

// Doc bieu thuc va dung cay, khong can tra cuu gia tri bien.
static ExprNode* readSymbolicTree() {
    std::string s, errMsg;
    int errPos = 0;
    TokenList tokens{}, postfix{};

    std::cout << "Nhap bieu thuc: ";
    if (!std::getline(std::cin, s)) return nullptr;

    if (!tokenize(s, tokens, errPos, errMsg)) {
        std::cout << "Loi tai vi tri " << errPos
                  << ": " << errMsg << "\n";
        tlDestroy(tokens);
        return nullptr;
    }
    if (!checkSyntax(tokens, errPos, errMsg)) {
        std::cout << "Loi cu phap tai vi tri " << errPos
                  << ": " << errMsg << "\n";
        tlDestroy(tokens);
        return nullptr;
    }
    if (!infixToPostfix(tokens, postfix)) {
        std::cout << "Khong the chuyen sang hau to.\n";
        tlDestroy(tokens);
        tlDestroy(postfix);
        return nullptr;
    }

    ExprNode* root = buildTree(postfix);
    tlDestroy(tokens);
    tlDestroy(postfix);
    if (!root) std::cout << "Khong the dung cay bieu thuc.\n";
    return root;
}

static void printSymbolicTree(const ExprNode* root) {
    printByLevel(root);
    std::cout << "NLR: " << traverseNLR(root) << "\n"
              << "LNR: " << traverseLNR(root) << "\n"
              << "LRN: " << traverseLRN(root) << "\n"
              << "So nut: " << countNodes(root) << "\n"
              << "Chieu cao: " << treeHeight(root) << "\n";
}

void simplifyExpression() {
    ExprNode* root = readSymbolicTree();
    if (!root) return;
    std::cout << "Bieu thuc ban dau: " << traverseLNR(root) << "\n";
    std::cout << "So nut ban dau: " << countNodes(root) << "\n";

    // simplify co the huy nut goc cu, nen phai gan lai con tro.
    root = simplify(root);
    std::cout << "Bieu thuc rut gon: " << traverseLNR(root) << "\n";
    std::cout << "\n===== CAY SAU RUT GON =====\n";
    printSymbolicTree(root);
    std::cout << "Ap dung tren mien xac dinh cua bieu thuc goc.\n";
    destroyTree(root);
}

void differentiateExpression() {
    ExprNode* root = readSymbolicTree();
    if (!root) return;

    std::string var;
    std::cout << "Nhap bien can tinh dao ham: ";
    if (!std::getline(std::cin, var) || !validVariableName(var)) {
        std::cout << "Ten bien khong hop le.\n";
        destroyTree(root);
        return;
    }

    // derivative tao cay moi, khong thay doi cay goc.
    ExprNode* d = derivative(root, var);
    std::cout << "Bieu thuc ban dau: " << traverseLNR(root) << "\n";
    if (!d) {
        std::cout << "Khong ho tro dao ham bieu thuc nay (vi du: %).\n";
    } else {
        std::cout << "Dao ham theo " << var << ": "
                  << traverseLNR(d) << "\n";
        std::cout << "\n===== CAY DAO HAM =====\n";
        printSymbolicTree(d);
        std::cout << "Ket qua ap dung tren mien kha vi phu hop.\n";
    }
    destroyTree(d);
    destroyTree(root);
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
                  << "5. Rut gon bieu thuc\n"
                  << "6. Tinh dao ham theo bien\n"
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

        case 5:
            simplifyExpression();
            break;

        case 6:
            differentiateExpression();
            break;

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
