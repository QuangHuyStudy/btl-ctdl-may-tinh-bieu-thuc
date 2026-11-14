// evaluator.h - TV1 phu trach. Tinh gia tri bieu thuc hau to.
#ifndef EVALUATOR_H
#define EVALUATOR_H

#include <string>
#include "token.h"
#include "hash_table.h"

// Tinh gia tri bieu thuc hau to, tra cuu bien trong bang bam vars.
// Tra ve false neu loi (chia cho 0, bien chua gan, thieu toan hang...), errMsg mo ta loi.
bool evalPostfix(const TokenList& postfix, const HashTable& vars,
                 double& result, std::string& errMsg);

#endif
