#include "common.h"

s32 *func_0028A31C(void);
s32 func_0028A53C(s32 *, const void *);
void func_0031A7D8(s32, s32, s32, s32, s32, s32, u8);

void func_0031A540(const void *key, s32 x, s32 y, s32 a, s32 b, s32 c, u8 flags)
{
    s32 id = func_0028A53C(func_0028A31C(), key);
    if (id >= 0)
        func_0031A7D8(id, x, y, a, b, c, flags);
}
