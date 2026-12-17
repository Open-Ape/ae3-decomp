#include "common.h"
#include "m2c_macros.h"

s32 func_0038E4BC(void **model, const char *name);

void func_002B472C(void **model, const char *name)
{
    if (M2C_FIELD(model, u8 *, 0x1C)) {
        s32 index = func_0038E4BC(model, name);
        if (index >= 0) {
            M2C_FIELD(model, u64 *, 0x48) &= ~((u64)1 << index);
        }
    }
}
