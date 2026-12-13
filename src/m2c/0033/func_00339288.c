#include "common.h"
#include "m2c_macros.h"

extern f32 D_00635484;

void func_00339288(void *arg0) {
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x30), s32 *, 0x3F0) = (s32) (D_00635484 * 6.4999986f * 0.016666666f);
}
