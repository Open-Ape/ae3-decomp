#include "common.h"
#include "m2c_macros.h"

s32 func_00323908(void *, s32);
void func_00323A38(void *, u32);

void func_00330E9C(void *self)
{
    s32 state = M2C_FIELD(self, s32 *, 0x34);
    if (state != -1) {
        u32 i = func_00323908(self, state);
        void **table = M2C_FIELD(self, void ***, 0xC);
        if (i >= 8) i = 1;
        if (M2C_FIELD(*(void **)((u8 *)table + (i << 2)), u8 *, 0x76))
            i = 0;
        func_00323A38(self, i);
    }
}
