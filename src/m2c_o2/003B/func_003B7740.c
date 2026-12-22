#include "common.h"
#include "m2c_macros.h"

u32 func_003B88B8(); /* static */

u32 func_003B7740(void *arg0, f32 fparg0) {
    s32 i = *(s32 *)&fparg0;
    return func_003B88B8(M2C_FIELD(arg0, void **, 0x818), i ^ ((i >> 0x1F) | 0x80000000), 0);
}
