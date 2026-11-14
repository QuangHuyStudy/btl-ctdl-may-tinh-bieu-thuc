// file_io.h - TV4 phu trach. Doc/ghi tep du lieu.
#ifndef FILE_IO_H
#define FILE_IO_H

#include <string>
#include "hash_table.h"

// Doc cac bien tu tep khi khoi dong (dinh dang de xuat moi dong: ten gia_tri).
bool loadVariables(const std::string& path, HashTable& vars);

// Ghi cac bien ra tep khi thoat chuong trinh.
bool saveVariables(const std::string& path, const HashTable& vars);

// Co the them: doc tep bieu thuc mau (data/sample.txt) de chay thu hang loat.

#endif
