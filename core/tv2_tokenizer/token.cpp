#include "token.h"
void tlInit(TokenList& l) {
    l.capacity = 8;
    l.size = 0;
    l.items = new Token[l.capacity];
}
void tlAppend(TokenList& l, const Token& t) {
    if (l.size >= l.capacity) {
        l.capacity *= 2;
        Token* newItems = new Token[l.capacity];
        for (int i = 0; i < l.size; i++) {
            newItems[i] = l.items[i];
        }
        delete[] l.items;
        l.items = newItems;
    }
    l.items[l.size++] = t;
}
void tlDestroy(TokenList& l) {
    if (l.items != nullptr) {
        delete[] l.items;
        l.items = nullptr;
    }
    l.size = 0;
    l.capacity = 0;
}
