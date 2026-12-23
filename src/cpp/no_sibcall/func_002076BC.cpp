#include "common.h"

struct Table;
struct Key;
extern Table **D_006478D0;
extern "C" u128 func_004D2F28(Table **pt, const Key *key);

extern "C" u128 func_002076BC(const Key *key)
{
    return func_004D2F28(D_006478D0, key);
}
