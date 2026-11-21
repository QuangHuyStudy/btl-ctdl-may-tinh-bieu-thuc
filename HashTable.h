#pragma once
#include <string>
#include <iostream>

struct HNode {
    std::string name;
    double value;
    HNode* next;
};

class HashTable {
    int M;              
    int count;          
    bool autoRehash;    
    HNode** table;

    int hash(const std::string& s) const;
    void rehash(int newM);
public:
    explicit HashTable(int size = 101, bool autoRehash = true);
    ~HashTable();
    HashTable(const HashTable&) = delete;
    HashTable& operator=(const HashTable&) = delete;

    void set(const std::string& name, double value); 
    bool get(const std::string& name, double& value) const;
    bool remove(const std::string& name);
    void clear();

    int size() const { return count; }
    int bucketCount() const { return M; }
    double loadFactor() const { return (double)count / M; }
    int longestChain() const;
    // phuc vu in / ve GUI
    const HNode* bucketHead(int i) const { return table[i]; }

    void print(std::ostream& os = std::cout) const;
    bool saveToFile(const std::string& path) const;
    bool loadFromFile(const std::string& path);
};
