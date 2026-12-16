#include "common.h"
#include "m2c_macros.h"

void func_00323A38(void *, u32);

void func_00331540(void *self, u32 i)
{
    if (M2C_FIELD(M2C_FIELD(self, void **, 4), u8 *, 0x851)) {
        i = 11;
    } else {
        void **table = M2C_FIELD(self, void ***, 0xC);
        if (i >= 8) i = 1;
        if (M2C_FIELD(*(void **)((u8 *)table + (i << 2)), u8 *, 0x76))
            i = 0;
    }
    if (M2C_FIELD(self, u32 *, 0x10) != i)
        func_00323A38(self, i);
}
