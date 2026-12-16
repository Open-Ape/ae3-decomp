#include "common.h"
#include "m2c_macros.h"

s32 func_003A7318(s32 *, u32, s32);

s32 func_003A7540(void *self, s32 name)
{
    void *p = M2C_FIELD(self, void **, 0x10);
    s32 index = func_003A7318(M2C_FIELD(p, s32 **, 0x20), M2C_FIELD(p, u16 *, 0x2E), name);
    s32 result = -1;
    if (index >= 0)
        result = M2C_FIELD(p, u16 **, 0x1C)[index];
    return result;
}
