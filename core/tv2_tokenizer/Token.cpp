// token.cpp - cai dat TokenList (mang dong tu cai dat)
#include "token.h"

void tlInit(TokenList& l) {
    l.items = NULL;
    l.size = 0;
    l.capacity = 0;
}

void tlAppend(TokenList& l, const Token& t) {
    if (l.size == l.capacity) {                  
        int newCap = (l.capacity == 0) ? 8 : l.capacity * 2;
        Token* bigger = new Token[newCap];
        for (int i = 0; i < l.size; i++) bigger[i] = l.items[i];
        delete[] l.items;
        l.items = bigger;
        l.capacity = newCap;
    }
    l.items[l.size++] = t;                      
}

void tlDestroy(TokenList& l) {
    delete[] l.items;
    tlInit(l);
}