#include "HashTable.h"
#include <fstream>
#include <iomanip>
#include <limits>

HashTable::HashTable(int size, bool autoRehash)
    : M(size > 0 ? size : 101), count(0), autoRehash(autoRehash) {
    table = new HNode*[M];
    for (int i = 0; i < M; i++) table[i] = nullptr;
}

HashTable::~HashTable() { clear(); delete[] table; }

int HashTable::hash(const std::string& s) const {      // djb2
    unsigned long h = 5381;
    for (char c : s) h = h * 33 + (unsigned char)c;
    return (int)(h % (unsigned long)M);
}

void HashTable::rehash(int newM) {
    HNode** old = table;
    int oldM = M;
    M = newM;
    table = new HNode*[M];
    for (int i = 0; i < M; i++) table[i] = nullptr;
    for (int i = 0; i < oldM; i++) {                   
        HNode* p = old[i];
        while (p) {
            HNode* nxt = p->next;
            int j = hash(p->name);
            p->next = table[j];
            table[j] = p;
            p = nxt;
        }
    }
    delete[] old;
}

void HashTable::set(const std::string& name, double value) {
    int i = hash(name);
    for (HNode* p = table[i]; p; p = p->next)
        if (p->name == name) { p->value = value; return; }   
    table[i] = new HNode{ name, value, table[i] };           
    count++;
    if (autoRehash && loadFactor() > 0.75) rehash(M * 2 + 1);
}

bool HashTable::get(const std::string& name, double& value) const {
    for (HNode* p = table[hash(name)]; p; p = p->next)
        if (p->name == name) { value = p->value; return true; }
    return false;
}

bool HashTable::remove(const std::string& name) {
    int i = hash(name);
    HNode *p = table[i], *q = nullptr;
    while (p && p->name != name) { q = p; p = p->next; }
    if (!p) return false;
    if (q) q->next = p->next; else table[i] = p->next;
    delete p;
    count--;
    return true;
}

void HashTable::clear() {
    for (int i = 0; i < M; i++) {
        HNode* p = table[i];
        while (p) { HNode* t = p; p = p->next; delete t; }
        table[i] = nullptr;
    }
    count = 0;
}

int HashTable::longestChain() const {
    int best = 0;
    for (int i = 0; i < M; i++) {
        int len = 0;
        for (HNode* p = table[i]; p; p = p->next) len++;
        if (len > best) best = len;
    }
    return best;
}

void HashTable::print(std::ostream& os) const {
    for (int i = 0; i < M; i++) {
        if (!table[i]) continue;
        os << "[" << i << "] ";
        for (HNode* p = table[i]; p; p = p->next)
            os << p->name << "=" << p->value << (p->next ? " -> " : "");
        os << "\n";
    }
    os << "So bien: " << count << ", so bucket: " << M
       << ", he so tai: " << loadFactor()
       << ", chuoi dai nhat: " << longestChain() << "\n";
}

bool HashTable::saveToFile(const std::string& path) const {
    std::ofstream f(path);
    if (!f) return false;

    f << std::setprecision(
        std::numeric_limits<double>::max_digits10);

    for (int i = 0; i < M; i++)
        for (HNode* p = table[i]; p; p = p->next)
            f << p->name << " " << p->value << "\n";

    f.close();
    return !f.fail();
}

bool HashTable::loadFromFile(const std::string& path) {
    std::ifstream f(path);
    if (!f) return false;
    std::string name; double v;
    while (f >> name >> v) set(name, v);
    return true;
}
