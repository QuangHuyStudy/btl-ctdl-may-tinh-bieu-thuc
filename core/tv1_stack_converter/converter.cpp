#include "converter.h"
#include "stack.h"

int precedence(const Token& op) {
    if (op.type != TOK_OPERATOR) return 0;
    if (op.unary) return 3;
    char c = op.text[0];
    if (c == '+' || c == '-') return 1;
    if (c == '*' || c == '/' || c == '%') return 2;
    if (c == '^') return 4;
    return 0;
}

bool isRightAssociative(const Token& op) {
    if (op.type != TOK_OPERATOR) return false;
    return op.unary || op.text[0] == '^';
}

bool infixToPostfix(const TokenList& infix, TokenList& postfix) {
    tlInit(postfix);
    Stack<Token> ops;
    stackInit(ops);
    Token top;
    bool ok = true;

    for (int i = 0; i < infix.size && ok; i++) {
        const Token& t = infix.items[i];

        switch (t.type) {
        case TOK_NUMBER:
        case TOK_VARIABLE:
            tlAppend(postfix, t);
            break;

        case TOK_FUNCTION:
            stackPush(ops, t);
            break;

        case TOK_OPERATOR:
            if (t.unary) {
                stackPush(ops, t);
                break;
            }
            while (stackTop(ops, top) && top.type == TOK_OPERATOR &&
                   (precedence(top) > precedence(t) ||
                    (precedence(top) == precedence(t) && !isRightAssociative(t)))) {
                stackPop(ops, top);
                tlAppend(postfix, top);
            }
            stackPush(ops, t);
            break;

        case TOK_LPAREN:
            stackPush(ops, t);
            break;

        case TOK_RPAREN: {
            bool foundLeft = false;
            while (stackPop(ops, top)) {
                if (top.type == TOK_LPAREN) { foundLeft = true; break; }
                tlAppend(postfix, top);
            }
            if (!foundLeft) { ok = false; break; }
            if (stackTop(ops, top) && top.type == TOK_FUNCTION) {
                stackPop(ops, top);
                tlAppend(postfix, top);
            }
            break;
        }
        }
    }

    while (ok && stackPop(ops, top)) {
        if (top.type == TOK_LPAREN) { ok = false; break; }
        tlAppend(postfix, top);
    }

    stackDestroy(ops);
    if (!ok) {
        tlDestroy(postfix);
        return false;
    }
    return true;
}

static void insertAt(TokenList& l, int pos, const Token& t) {
    tlAppend(l, t);
    for (int i = l.size - 1; i > pos; i--)
        l.items[i] = l.items[i - 1];
    l.items[pos] = t;
}

bool infixToPrefix(const TokenList& infix, TokenList& prefix) {
    tlInit(prefix);
    TokenList postfix;
    if (!infixToPostfix(infix, postfix)) return false;

    Stack<int> starts;
    stackInit(starts);
    bool ok = true;

    for (int i = 0; i < postfix.size && ok; i++) {
        const Token& t = postfix.items[i];
        int a = 0, b = 0;
        bool isOperand = (t.type == TOK_NUMBER || t.type == TOK_VARIABLE);
        bool isUnaryOp = (t.type == TOK_FUNCTION) ||
                         (t.type == TOK_OPERATOR && t.unary);

        if (isOperand) {
            stackPush(starts, prefix.size);
            tlAppend(prefix, t);
        } else if (isUnaryOp) {
            if (!stackPop(starts, a)) { ok = false; break; }
            insertAt(prefix, a, t);
            stackPush(starts, a);
        } else {
            if (!stackPop(starts, b) || !stackPop(starts, a)) { ok = false; break; }
            insertAt(prefix, a, t);
            stackPush(starts, a);
        }
    }

    if (ok && starts.size != 1) ok = false;

    stackDestroy(starts);
    tlDestroy(postfix);
    if (!ok) {
        tlDestroy(prefix);
        return false;
    }
    return true;
}
