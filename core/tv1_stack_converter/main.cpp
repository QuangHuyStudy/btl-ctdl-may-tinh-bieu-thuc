// main.cpp - TV1 phu trach. Chuong trinh chinh + menu console.
#include <iostream>
#include <string>
#include "stack.h"
#include "token.h"
#include "tokenizer.h"
#include "syntax_checker.h"
#include "converter.h"
#include "evaluator.h"
#include "expr_tree.h"
#include "hash_table.h"
#include "file_io.h"

int main() {
    HashTable vars;
    htInit(vars);
    loadVariables("data/variables.txt", vars);   // doc bien khi khoi dong

    int choice = -1;
    while (choice != 0) {
        std::cout << "\n===== MAY TINH BIEU THUC =====\n"
                  << "1. Nhap bieu thuc va tinh\n"
                  << "2. Gan bien\n"
                  << "3. Xem cac bien\n"
                  << "0. Thoat\n"
                  << "Chon: ";
        std::cin >> choice;
        std::cin.ignore(10000, '\n');

        if (choice == 1) {
            std::string s;
            std::cout << "Nhap bieu thuc: ";
            std::getline(std::cin, s);
            // TODO (TV1): ghep luong xu ly
            //  1. tokenize(s, tokens, errPos, errMsg)        (TV2)
            //  2. checkSyntax(tokens, errPos, errMsg)        (TV2)  -> loi thi in vi tri loi
            //  3. infixToPostfix(tokens, postfix)            (TV1)
            //  4. evalPostfix(postfix, vars, value, errMsg)  (TV1)  -> in ket qua
            //  5. buildTree(postfix) roi in traverseNLR / LNR / LRN, printByLevel (TV3)
            //  6. destroyTree(root), tlDestroy(...) cho moi TokenList
        } else if (choice == 2) {
            // TODO (TV1): nhap "x = 3" hoac nhap ten bien va gia tri, goi htSet
        } else if (choice == 3) {
            // TODO (TV1): in cac bien dang co (can them ham duyet bang bam, nho TV4)
        }
    }

    saveVariables("data/variables.txt", vars);   // ghi bien khi thoat
    htDestroy(vars);                              // giai phong bo nho
    return 0;
}
