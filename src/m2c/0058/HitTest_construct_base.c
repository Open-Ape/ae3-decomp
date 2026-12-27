#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK PlayerHit_table;

void HitTest_construct_base(M2C_UNK **arg0, void *arg1, s64 arg2, f32 fparg0, f32 fparg1) {
    M2C_FIELD(arg0, s64 *, 8) = arg2;
    M2C_FIELD(arg0, void **, 0x10) = arg1;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &PlayerHit_table;
    M2C_FIELD(arg0, f32 *, 0x14) = fparg0;
    M2C_FIELD(arg0, f32 *, 0x18) = fparg1;
    M2C_FIELD(arg0, s32 *, 0x1C) = 0;
    M2C_FIELD(arg0, s32 *, 0x20) = 0;
}
