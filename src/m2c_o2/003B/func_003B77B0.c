#include "common.h"
#include "m2c_macros.h"

s32 func_003B8958();  /* static */

void func_003B77B0(void *arg0, f32 fparg0) {
    s32 i = *(s32 *)&fparg0;
    func_003B8958(M2C_FIELD(arg0, void **, 0x818), i ^ ((i >> 0x1F) | 0x80000000), 0);
}
