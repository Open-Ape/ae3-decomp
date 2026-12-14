#include "common.h"

struct Table;
struct Key;
extern Table **D_00647B90;
extern "C" s32 func_0036D6F4(Table **pt, const Key *key);

extern "C" s32 func_0021F9B4(const Key *key)
{
    return func_0036D6F4(D_00647B90, key);
}
