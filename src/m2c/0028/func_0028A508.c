#include "common.h"

void func_0035AB88(s8 *, const char *);
s32 func_00521648(s32 **, s8 *);

s32 func_0028A508(s32 *manager, const char *key)
{
    s8 name[0x20];
    func_0035AB88(name, key);
    return func_00521648((s32 **)*manager, name);
}
