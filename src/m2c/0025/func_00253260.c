#include "common.h"

typedef struct { u128 a, b; } Name;
extern s32 *func_0050BDDC(void *table, const void *key);

s32 func_00253260(void ***self, const Name *name)
{
    s32 *value = func_0050BDDC(*self, name);
    return value ? *value : -1;
}
