// hash_table.h - TV4 phu trach. Bang bam ket noi truc tiep (chaining) luu bien.
#ifndef HASH_TABLE_H
#define HASH_TABLE_H

#include <string>

struct VarEntry {
    std::string name;
    double value;
    VarEntry* next;     // chuoi xu ly dung do
};

struct HashTable {
    VarEntry** buckets; // mang cac con tro dau chuoi
    int size;           // so bucket
    int count;          // so bien dang luu
};

void htInit(HashTable& h, int size = 101);
unsigned int htHash(const std::string& key, int size);   // Horner hoac djb2
void htSet(HashTable& h, const std::string& name, double value); // them hoac cap nhat
bool htGet(const HashTable& h, const std::string& name, double& value);
bool htRemove(HashTable& h, const std::string& name);
void htDestroy(HashTable& h);

#endif
