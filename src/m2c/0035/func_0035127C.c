#include "common.h"
#include "m2c_macros.h"

s32 func_003512F4(void *, s32);
void func_00351324(void *, s32);
s32 func_00351218(void *);

s32 func_0035127C(void *self, s32 current)
{
    while (current) {
        M2C_FIELD(self, u8 *, 0x2A) = 1;
        if (func_003512F4(self, current))
            return current;
        func_00351324(self, current);
        current = func_00351218(M2C_FIELD(self, void **, 0x24));
    }
    return 0;
}
