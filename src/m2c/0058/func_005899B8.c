#include "common.h"
#include "m2c_macros.h"

void func_00353560(void *, s128, s128, s32);

s32 func_005899B8(void *self)
{
    void *owner = M2C_FIELD(self, void **, 0x20);
    if (--M2C_FIELD(self, s32 *, 0x1B0) == 0) {
        func_00353560(M2C_FIELD(owner, void **, 0x40C), 0, 0, 0);
        /* matching device: keep owner live here. */
        __asm__ volatile("" : : "r"(owner));
        return M2C_FIELD(M2C_FIELD(owner, void **, 0x40C), s32 *, 8) > 0 ? 3 : 4;
    }
    return 0;
}
