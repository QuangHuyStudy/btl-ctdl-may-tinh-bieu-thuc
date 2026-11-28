// expr_tree.cpp - TV3 phu trach. Cay bieu thuc nhi phan.
// Khong dung vector/stack/map/queue/sort cua STL. new nao cung co delete.
#include "expr_tree.h"
#include "stack.h"      // Stack<T> cua TV1 (ham tu do: stackPush, stackPop, ...)
#include <iostream>
#include <cmath>
#include <cstdio>
#include <cctype>

// ---------- Phan loai token ----------
static bool isOperand(const Token& t)  { return t.type == TOK_NUMBER || t.type == TOK_VARIABLE; }
static bool isFunc(const Token& t)     { return t.type == TOK_FUNCTION; }
static bool isUnary(const Token& t)    { return t.type == TOK_OPERATOR && t.unary; }
static bool isBinary(const Token& t)   { return t.type == TOK_OPERATOR && !t.unary; }

static char opChar(const Token& t) { return t.text.empty() ? ' ' : t.text[0]; }

// Chuoi hien thi cua mot nut (so thi dinh dang tu value, vi text co the rong).
// Dau am mot ngoi in la "~" o tien to/hau to de khong nham voi tru hai ngoi.
static std::string nodeStr(const ExprNode* n, bool forLNR = false) {
    const Token& t = n->tok;
    if (t.type == TOK_NUMBER) {
        char buf[64];
        std::snprintf(buf, sizeof(buf), "%.10g", t.value);
        return buf;
    }
    if (isUnary(t)) return forLNR ? "-" : "~";
    return t.text;
}

static bool isLeaf(const ExprNode* n) { return n->left == nullptr && n->right == nullptr; }

static ExprNode* makeNode(const Token& t, ExprNode* l, ExprNode* r) {
    ExprNode* n = new ExprNode;
    n->tok = t;
    n->left = l;
    n->right = r;
    return n;
}

// ---------- Huy cay (LRN) ----------
void destroyTree(ExprNode*& root) {
    if (root == nullptr) return;
    destroyTree(root->left);
    destroyTree(root->right);
    delete root;
    root = nullptr;
}

// ---------- Dung cay tu hau to ----------
ExprNode* buildTree(const TokenList& postfix) {
    Stack<ExprNode*> st;
    stackInit(st);
    bool ok = true;

    for (int i = 0; i < postfix.size && ok; i++) {
        const Token& t = postfix.items[i];
        if (isOperand(t)) {
            stackPush(st, makeNode(t, nullptr, nullptr));
        } else if (isUnary(t) || isFunc(t)) {
            ExprNode* a = nullptr;
            if (!stackPop(st, a)) { ok = false; break; }
            stackPush(st, makeNode(t, a, nullptr));
        } else if (isBinary(t)) {
            ExprNode* r = nullptr;
            ExprNode* l = nullptr;
            if (!stackPop(st, r)) { ok = false; break; }   // toan hang phai pop truoc
            if (!stackPop(st, l)) { destroyTree(r); ok = false; break; }
            stackPush(st, makeNode(t, l, r));
        } else {
            ok = false;   // ngoac khong duoc xuat hien trong hau to
        }
    }

    ExprNode* root = nullptr;
    if (ok && !stackPop(st, root)) ok = false;     // hau to rong
    if (!stackIsEmpty(st)) ok = false;             // con du toan hang

    // Don moi nut con sot lai tren ngan xep
    ExprNode* x = nullptr;
    while (stackPop(st, x)) destroyTree(x);
    stackDestroy(st);

    if (!ok) { destroyTree(root); return nullptr; }
    return root;
}

// ---------- Duyet NLR / LRN ----------
static void nlr(const ExprNode* r, std::string& out) {
    if (!r) return;
    if (!out.empty()) out += ' ';
    out += nodeStr(r);
    nlr(r->left, out);
    nlr(r->right, out);
}

static void lrn(const ExprNode* r, std::string& out) {
    if (!r) return;
    lrn(r->left, out);
    lrn(r->right, out);
    if (!out.empty()) out += ' ';
    out += nodeStr(r);
}

std::string traverseNLR(const ExprNode* root) { std::string s; nlr(root, s); return s; }
std::string traverseLRN(const ExprNode* root) { std::string s; lrn(root, s); return s; }

// ---------- Duyet LNR (trung to, chen ngoac khi can) ----------
// + - = 1, * / % = 2, am mot ngoi = 3, ^ = 4, la/ham = 5
static int prec(const ExprNode* n) {
    const Token& t = n->tok;
    if (isUnary(t)) return 3;
    if (isBinary(t)) {
        char c = opChar(t);
        if (c == '+' || c == '-') return 1;
        if (c == '*' || c == '/' || c == '%') return 2;
        if (c == '^') return 4;
    }
    return 5;
}

static bool isPow(const ExprNode* n) { return isBinary(n->tok) && opChar(n->tok) == '^'; }

static void lnr(const ExprNode* r, std::string& out) {
    if (!r) return;

    if (isLeaf(r)) { out += nodeStr(r, true); return; }
