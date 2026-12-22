#include "common.h"
#include "m2c_macros.h"

M2C_UNK (***func_0015958C())(M2C_UNK);              /* extern */
s32 (***func_0015DCDC(u32 arg0, s32 arg1))(M2C_UNK); /* static */
typedef struct { void *a; s32 b; } S15AA60;
extern S15AA60 D_00635530;

void func_0015AA60(s32 arg0, s32 arg1) {
    if (((arg1 ^ 0xFFFF) | (arg0 ^ 1)) != 0) {
        goto block_2;
    }
    D_00635530.a = 0;
    D_00635530.b = 0;
block_2:
    return;
}
