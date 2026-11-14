// expr_tree.h - TV3 phu trach. Cay bieu thuc nhi phan.
#ifndef EXPR_TREE_H
#define EXPR_TREE_H

#include <string>
#include "token.h"
#include "hash_table.h"

struct ExprNode {
    Token tok;
    ExprNode* left;
    ExprNode* right;
};

// Dung cay tu bieu thuc hau to (dung Stack<ExprNode*> cua TV1).
// Tra ve nullptr neu hau to khong hop le.
ExprNode* buildTree(const TokenList& postfix);

// Giai phong toan bo cay (duyet LRN), dat root = nullptr.
void destroyTree(ExprNode*& root);

// Ba phep duyet, tra ve chuoi de console va GUI deu dung duoc.
std::string traverseNLR(const ExprNode* root);  // tien to
std::string traverseLNR(const ExprNode* root);  // trung to (nho chen ngoac khi can)
std::string traverseLRN(const ExprNode* root);  // hau to

// In cay theo muc (dung hang doi tu cai dat, KHONG dung std::queue).
void printByLevel(const ExprNode* root);

int countNodes(const ExprNode* root);
int treeHeight(const ExprNode* root);

// Tinh gia tri truc tiep tren cay.
bool evalTree(const ExprNode* root, const HashTable& vars,
              double& result, std::string& errMsg);

// Nang cao (neu con thoi gian):
// ExprNode* simplify(ExprNode* root);                    // x*1 -> x, 0+x -> x
// ExprNode* derivative(const ExprNode* root, const std::string& var);

#endif
