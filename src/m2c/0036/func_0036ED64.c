#include "common.h"

extern u8 D_00698E40;
void func_0036E05C(void);
void *func_0036E368(u32);

s32 func_0036ED64(s32 size)
{
    if (!D_00698E40) {
        func_0036E05C();
        D_00698E40 = 1;
    }
    return (s32)func_0036E368(size);
}
