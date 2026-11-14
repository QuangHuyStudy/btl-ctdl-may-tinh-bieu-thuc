// stack.h - TV1 phu trach. Ngan xep tu cai dat bang DSLK don (template).
// Toan bo cai dat nam trong .h vi la template. TV2, TV3 dung chung.
#ifndef STACK_H
#define STACK_H

template <typename T>
struct StackNode {
    T data;
    StackNode<T>* next;
};

template <typename T>
struct Stack {
    StackNode<T>* top;
    int size;
};

template <typename T>
void stackInit(Stack<T>& s) {
    s.top = nullptr;
    s.size = 0;
}

template <typename T>
bool stackIsEmpty(const Stack<T>& s) {
    return s.top == nullptr;
}

template <typename T>
void stackPush(Stack<T>& s, const T& x) {
    StackNode<T>* p = new StackNode<T>{x, s.top};
    s.top = p;
    s.size++;
}

// Lay phan tu dinh ra va xoa khoi ngan xep. Tra ve false neu ngan xep rong.
template <typename T>
bool stackPop(Stack<T>& s, T& out) {
    if (s.top == nullptr) return false;
    StackNode<T>* p = s.top;
    out = p->data;
    s.top = p->next;
    delete p;
    s.size--;
    return true;
}

// Xem phan tu dinh (khong xoa). Tra ve false neu ngan xep rong.
template <typename T>
bool stackTop(const Stack<T>& s, T& out) {
    if (s.top == nullptr) return false;
    out = s.top->data;
    return true;
}

template <typename T>
void stackDestroy(Stack<T>& s) {
    while (s.top != nullptr) {
        StackNode<T>* p = s.top;
        s.top = p->next;
        delete p;
    }
    s.size = 0;
}

#endif
