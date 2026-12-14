#include "common.h"

struct Table;
struct Key;
extern Table **D_006490CC;
extern "C" s32 func_00240064(Table **pt, const Key *key);

extern "C" s32 func_0024025C(const Key *key)
{
    return func_00240064(D_006490CC, key);
}
