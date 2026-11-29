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

    if (isFunc(r->tok)) {                          // f(...)
        out += r->tok.text;
        out += '(';
        lnr(r->left, out);
        out += ')';
        return;
    }

    if (isUnary(r->tok)) {                         // -x hoac -(a+b)
        out += '-';
        bool paren = r->left && isBinary(r->left->tok);
        if (paren) out += '(';
        lnr(r->left, out);
        if (paren) out += ')';
        return;
    }

    int p = prec(r);
    bool pow = isPow(r);
    // Trai: ngoac neu uu tien thap hon; voi ^ (ket hop phai) bang nhau cung ngoac; (-a)^b can ngoac.
    bool pl = r->left && (prec(r->left) < p ||
              (pow && (prec(r->left) == p || isUnary(r->left->tok))));
    // Phai: ngoac neu thap hon; voi + - * / % (ket hop trai) bang nhau cung ngoac.
    bool pr = r->right && (prec(r->right) < p || (!pow && prec(r->right) == p));

    if (pl) out += '(';
    lnr(r->left, out);
    if (pl) out += ')';
    out += ' ';
    out += r->tok.text;
    out += ' ';
    if (pr) out += '(';
    lnr(r->right, out);
    if (pr) out += ')';
}

std::string traverseLNR(const ExprNode* root) { std::string s; lnr(root, s); return s; }

// ---------- Hang doi tu cai dat (DSLK don) ----------
struct QNode { const ExprNode* data; QNode* next; };
struct NodeQueue { QNode* head; QNode* tail; int size; };

static void qInit(NodeQueue& q) { q.head = q.tail = nullptr; q.size = 0; }
static bool qEmpty(const NodeQueue& q) { return q.head == nullptr; }

static void qPush(NodeQueue& q, const ExprNode* x) {
    QNode* n = new QNode{x, nullptr};
    if (q.tail) q.tail->next = n; else q.head = n;
    q.tail = n;
    q.size++;
}

static const ExprNode* qPop(NodeQueue& q) {
    QNode* n = q.head;
    const ExprNode* x = n->data;
    q.head = n->next;
    if (!q.head) q.tail = nullptr;
    delete n;
    q.size--;
    return x;
}

static void qDestroy(NodeQueue& q) { while (!qEmpty(q)) qPop(q); }

// ---------- In theo muc ----------
void printByLevel(const ExprNode* root) {
    if (!root) { std::cout << "(cay rong)\n"; return; }
    NodeQueue q;
    qInit(q);
    qPush(q, root);
    int level = 0;
    while (!qEmpty(q)) {
        int cnt = q.size;                    // so nut cua muc hien tai
        std::cout << "Muc " << level << ":";
        for (int i = 0; i < cnt; i++) {
            const ExprNode* cur = qPop(q);
            std::cout << ' ' << nodeStr(cur);
            if (cur->left)  qPush(q, cur->left);
            if (cur->right) qPush(q, cur->right);
        }
        std::cout << '\n';
        level++;
    }
    qDestroy(q);
}

// ---------- Dem nut, chieu cao ----------
int countNodes(const ExprNode* root) {
    if (!root) return 0;
    return 1 + countNodes(root->left) + countNodes(root->right);
}

int treeHeight(const ExprNode* root) {          // cay rong = 0, nut la = 1
    if (!root) return 0;
    int hl = treeHeight(root->left);
    int hr = treeHeight(root->right);
    return 1 + (hl > hr ? hl : hr);
}

// ---------- Tinh gia tri truc tiep tren cay ----------
static bool evalRec(const ExprNode* n, const HashTable& vars,
                    double& res, std::string& err) {
    if (!n) { err = "Cay khong hop le (thieu nut)"; return false; }
    const Token& t = n->tok;

    if (t.type == TOK_NUMBER) { res = t.value; return true; }

    if (t.type == TOK_VARIABLE) {
        if (!vars.get(t.text, res)) {
            err = "Bien chua duoc gan gia tri: " + t.text;
            return false;
        }
        return true;
    }

    if (isUnary(t)) {
        double a;
        if (!evalRec(n->left, vars, a, err)) return false;
        res = -a;
        return true;
    }

    if (isFunc(t)) {
        double a;
        if (!evalRec(n->left, vars, a, err)) return false;
        std::string f = "";                       // tokenizer cho phep SIN/Sin -> doi ve chu thuong
        for (size_t k = 0; k < t.text.size(); k++)
            f += (char)std::tolower((unsigned char)t.text[k]);
        if (f == "sin")       res = std::sin(a);
        else if (f == "cos")  res = std::cos(a);
        else if (f == "tan") {
            if (std::fabs(std::cos(a)) < 1e-12) {
                err = "tan khong xac dinh";
                return false;
            }
            res = std::tan(a);
        } else if (f == "cot") {
            if (std::fabs(std::sin(a)) < 1e-12) {
                err = "cot khong xac dinh";
                return false;
            }
            res = std::cos(a) / std::sin(a);
        }
        else if (f == "exp")  res = std::exp(a);
        else if (f == "abs")  res = std::fabs(a);
        else if (f == "sqrt") {
            if (a < 0) { err = "sqrt cua so am"; return false; }
            res = std::sqrt(a);
        } else if (f == "ln") {
            if (a <= 0) { err = "ln cua so khong duong"; return false; }
            res = std::log(a);
        } else if (f == "log") {
            if (a <= 0) { err = "log cua so khong duong"; return false; }
            res = std::log10(a);
        } else {
            err = "Ham khong duoc ho tro: " + t.text;
            return false;
        }
        return true;
    }

    if (isBinary(t)) {
        double a, b;
        if (!evalRec(n->left, vars, a, err)) return false;
        if (!evalRec(n->right, vars, b, err)) return false;
        switch (opChar(t)) {
            case '+': res = a + b; break;
            case '-': res = a - b; break;
            case '*': res = a * b; break;
            case '/':
                if (b == 0) { err = "Chia cho 0"; return false; }
                res = a / b;
                break;
            case '%':
                if (b == 0) { err = "Chia lay du cho 0"; return false; }
                res = std::fmod(a, b);
                break;
            case '^': res = std::pow(a, b); break;
            default:
                err = "Toan tu khong hop le: " + t.text;
                return false;
        }
        return true;
    }

    err = "Token khong hop le tren cay";
    return false;
}

bool evalTree(const ExprNode* root, const HashTable& vars,
              double& result, std::string& errMsg) {
    errMsg.clear();
    result = 0;

    if (!root) {
        errMsg = "Cay rong";
        return false;
    }

    double v = 0;

    if (!evalRec(root, vars, v, errMsg))
        return false;

    if (!std::isfinite(v)) {
        errMsg = "Ket qua khong xac dinh hoac vuot gioi han";
        return false;
    }

    result = v;
    return true;
}

// ---------- Nang cao: rut gon va dao ham cay bieu thuc ----------
// Moi cay con chi co mot chu so huu; khong chia se con tro.
static ExprNode* advCopy(const ExprNode* n) {
    if (!n) return nullptr;
    return makeNode(n->tok, advCopy(n->left), advCopy(n->right));
}

static ExprNode* advUnary(ExprNode* a) {
    Token t{TOK_OPERATOR, 0, "-", -1, true};
    return makeNode(t, a, nullptr);
}

static ExprNode* advNumber(double v) {
    // So am la nut am mot ngoi, de in ngoac dung khi co luy thua.
    Token t{TOK_NUMBER, std::fabs(v), "", -1, false};
    ExprNode* n = makeNode(t, nullptr, nullptr);
    return v < 0 ? advUnary(n) : n;
}

static ExprNode* advOp(char op, ExprNode* a, ExprNode* b) {
    Token t{TOK_OPERATOR, 0, std::string(1, op), -1, false};
    return makeNode(t, a, b);
}

static ExprNode* advFunc(const std::string& f, ExprNode* a) {
    Token t{TOK_FUNCTION, 0, f, -1, false};
    return makeNode(t, a, nullptr);
}

static bool advConst(const ExprNode* n, double& v) {
    if (!n) return false;
    if (n->tok.type == TOK_NUMBER && isLeaf(n)) {
        v = n->tok.value;
        return std::isfinite(v);
    }
    if (isUnary(n->tok) && n->left && !n->right &&
        n->left->tok.type == TOK_NUMBER && isLeaf(n->left)) {
        v = -n->left->tok.value;
        return std::isfinite(v);
    }
    return false;
}

static bool advIs(const ExprNode* n, double k) {
    double v;
    return advConst(n, v) && v == k;
}

// Tach cay con can giu truoc khi huy nut cha va cay con con lai.
static ExprNode* advKeep(ExprNode* n, bool left) {
    ExprNode* kept = left ? n->left : n->right;
    if (left) n->left = nullptr;
    else n->right = nullptr;
    destroyTree(n);
    return kept;
}

// Ham nhan quyen so huu root; phai gan lai root = simplify(root).
// Cac dong nhat thuc duoc ap dung tren mien xac dinh cua cay goc.
ExprNode* simplify(ExprNode* root) {
    if (!root) return nullptr;
    root->left = simplify(root->left);
    root->right = simplify(root->right);
    if (isUnary(root->tok) && root->left && isUnary(root->left->tok)) {
        ExprNode* child = advKeep(root, true);
        return advKeep(child, true);  // -(-u) -> u
    }
    if (!isBinary(root->tok) || !root->left || !root->right)
        return root;

    ExprNode* a = root->left;
    ExprNode* b = root->right;
    double x, y, z = 0;
    char op = opChar(root->tok);
    // Gap hang so: chi thay neu phep tinh hop le va huu han.
    if (advConst(a, x) && advConst(b, y)) {
        bool ok = true;
        switch (op) {
            case '+': z = x + y; break;
            case '-': z = x - y; break;
            case '*': z = x * y; break;
            case '/': if (y == 0) ok = false; else z = x / y; break;
            case '%': if (y == 0) ok = false; else z = std::fmod(x, y); break;
            case '^': z = std::pow(x, y); break;
            default: ok = false;
        }
        if (ok && std::isfinite(z)) {
            destroyTree(root);
            return advNumber(z);
        }
    }
    switch (op) {
        case '+':
            if (advIs(a, 0)) return advKeep(root, false);
            if (advIs(b, 0)) return advKeep(root, true);
            break;
        case '-':
            if (advIs(b, 0)) return advKeep(root, true);
            if (advIs(a, 0)) return advUnary(advKeep(root, false));
            break;
        case '*':
            if (advIs(a, 0) || advIs(b, 0)) {
                destroyTree(root);
                return advNumber(0);
            }
            if (advIs(a, 1)) return advKeep(root, false);
            if (advIs(b, 1)) return advKeep(root, true);
            break;
        case '/':
            if (advIs(b, 1)) return advKeep(root, true);
            break;
        case '^':
            if (advIs(b, 1)) return advKeep(root, true);
            break;
    }
    return root;
}

// Tao cay dao ham moi. nullptr neu gap phep toan khong ho tro.
static ExprNode* advDiff(const ExprNode* n, const std::string& var) {
    if (!n) return nullptr;
    const Token& t = n->tok;
    if (t.type == TOK_NUMBER) return advNumber(0);
    if (t.type == TOK_VARIABLE) return advNumber(t.text == var ? 1 : 0);
    if (isUnary(t)) {
        ExprNode* d = advDiff(n->left, var);
        return d ? advUnary(d) : nullptr;
    }
    if (isFunc(t)) {
        const ExprNode* u = n->left;
        std::string f = t.text;
        for (char& c : f) c = (char)std::tolower((unsigned char)c);
        ExprNode* du = advDiff(u, var);
        if (!du) return nullptr;
        ExprNode* factor = nullptr;
        if (f == "sin") factor = advFunc("cos", advCopy(u));
        else if (f == "cos") factor = advUnary(advFunc("sin", advCopy(u)));
        else if (f == "tan") factor = advOp('/', advNumber(1),
            advOp('^', advFunc("cos", advCopy(u)), advNumber(2)));
        else if (f == "cot") factor = advUnary(advOp('/', advNumber(1),
            advOp('^', advFunc("sin", advCopy(u)), advNumber(2))));
        else if (f == "exp") factor = advFunc("exp", advCopy(u));
        else if (f == "ln") factor = advOp('/', advNumber(1), advCopy(u));
        else if (f == "log") factor = advOp('/', advNumber(1),
            advOp('*', advCopy(u), advFunc("ln", advNumber(10))));
        else if (f == "sqrt") factor = advOp('/', advNumber(1),
            advOp('*', advNumber(2), advFunc("sqrt", advCopy(u))));
        else if (f == "abs") factor = advOp('/', advCopy(u), advFunc("abs", advCopy(u)));
        if (!factor) { destroyTree(du); return nullptr; }
        return advOp('*', factor, du); // quy tac ham hop
    }
    if (!isBinary(t) || !n->left || !n->right) return nullptr;
    char op = opChar(t);
    if (op != '+' && op != '-' && op != '*' && op != '/' && op != '^')
        return nullptr; // % khong ho tro dao ham
    const ExprNode* u = n->left;
    const ExprNode* v = n->right;
    ExprNode* du = advDiff(u, var);
    if (!du) return nullptr;
    ExprNode* dv = advDiff(v, var);
    if (!dv) { destroyTree(du); return nullptr; }
    switch (op) {
        case '+': case '-': return advOp(op, du, dv);
        case '*': return advOp('+', advOp('*', du, advCopy(v)),
                                    advOp('*', advCopy(u), dv));
        case '/': return advOp('/', advOp('-', advOp('*', du, advCopy(v)),
                                                advOp('*', advCopy(u), dv)),
                                    advOp('^', advCopy(v), advNumber(2)));
        case '^': {
            double k;
            if (advConst(v, k)) {
                destroyTree(dv);
                if (k == 0) { destroyTree(du); return advNumber(0); }
                if (k == 1) return du;
                return advOp('*', advOp('*', advNumber(k),
                    advOp('^', advCopy(u), advNumber(k - 1))), du);
            }
            // u^v * (v' * ln(u) + v * u'/u), tren mien u > 0.
            return advOp('*', advCopy(n), advOp('+',
                advOp('*', dv, advFunc("ln", advCopy(u))),
                advOp('*', advCopy(v), advOp('/', du, advCopy(u)))));
        }
    }
    destroyTree(du);
    destroyTree(dv);
    return nullptr;
}

ExprNode* derivative(const ExprNode* root, const std::string& var) {
    if (!root || var.empty()) return nullptr;
    // Cay dao ham duoc rut gon sau khi tao.
    // Khong sua cay goc cua nguoi goi.
    ExprNode* d = advDiff(root, var);
    return simplify(d);
}
