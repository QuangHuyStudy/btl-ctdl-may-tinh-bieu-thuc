// Chuong trinh console test rieng phan bang bam (De tai 8).
#include <iostream>
#include <chrono>
#include <cstdlib>
#include <string>
#include "HashTable.h"
using namespace std;
using Clock = chrono::high_resolution_clock;

struct LNode { string name; double value; LNode* next; };

string randomName(int i) {
    string s;
    for (int k = 0; k < 6; k++) s += char('a' + rand() % 26);
    return s + to_string(i);                    
}

void benchmark() {
    const int sizes[] = { 1000, 10000, 100000 };
    const int Q = 1000;                        
    cout << "N\tChen N bien (ms)\t" << Q << " tra cuu - bang bam (ms)\t"
         << Q << " tra cuu - DSLK (ms)\tHe so tai\tChuoi dai nhat\n";
    for (int n : sizes) {
        string* keys = new string[n];
        for (int i = 0; i < n; i++) keys[i] = randomName(i);

        HashTable ht(101, true);
        auto t1 = Clock::now();
        for (int i = 0; i < n; i++) ht.set(keys[i], i);
        auto t2 = Clock::now();
        double v; volatile double sink = 0;
        for (int q = 0; q < Q; q++) { ht.get(keys[rand() % n], v); sink += v; }
        auto t3 = Clock::now();

        LNode* head = nullptr;                  
        for (int i = 0; i < n; i++) head = new LNode{ keys[i], (double)i, head };
        auto t4 = Clock::now();
        for (int q = 0; q < Q; q++) {
            const string& k = keys[rand() % n];
            LNode* p = head;
            while (p && p->name != k) p = p->next;
            sink += p ? p->value : 0;
        }
        auto t5 = Clock::now();
        while (head) { LNode* t = head; head = head->next; delete t; }

        auto ms = [](Clock::time_point a, Clock::time_point b) {
            return chrono::duration<double, milli>(b - a).count(); };
        cout << n << "\t" << ms(t1, t2) << "\t\t\t" << ms(t2, t3) << "\t\t\t\t"
             << ms(t4, t5) << "\t\t\t" << ht.loadFactor() << "\t\t" << ht.longestChain() << "\n";
        delete[] keys;
    }
}

int main(int argc, char** argv) {
    HashTable ht(101);
    ht.loadFromFile("variables.txt");           
    if (argc > 1 && string(argv[1]) == "--bench") { benchmark(); return 0; }
    int choice;
    do {
        cout << "\n===== BANG BAM BIEN =====\n"
             << "1. Gan bien (them/cap nhat)\n"
             << "2. Tra cuu bien\n"
             << "3. Xoa bien\n"
             << "4. In bang bam\n"
             << "5. Do thoi gian\n"
             << "0. Thoat\n"
             << "Chon: ";
        if (!(cin >> choice)) break;
        string name; double v;
        switch (choice) {
        case 1:
            cout << "Ten bien: "; cin >> name;
            cout << "Gia tri: ";  cin >> v;
            ht.set(name, v);
            break;
        case 2:
            cout << "Ten bien: "; cin >> name;
            if (ht.get(name, v)) cout << name << " = " << v << "\n";
            else cout << "Bien chua khai bao!\n";
            break;
        case 3:
            cout << "Ten bien: "; cin >> name;
            cout << (ht.remove(name) ? "Da xoa.\n" : "Khong co bien nay.\n");
            break;
        case 4: ht.print(); break;
        case 5: benchmark(); break;
        }
    } while (choice != 0);
    ht.saveToFile("variables.txt");             
    return 0;
}
