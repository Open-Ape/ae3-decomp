#include "common.h"
#include "m2c_macros.h"

void func_001656F4(s32);
void func_0034AC78(void *, s32);

void func_0034BFB8(void *p, u8 flag)
{
    s32 i;
    func_001656F4(1);
    for (i = 0; i < M2C_FIELD(p, s32 *, 8); i++)
        func_0034AC78(M2C_FIELD(p, void ***, 4)[i], flag);
}
