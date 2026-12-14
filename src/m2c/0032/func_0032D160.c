#include "common.h"
void *_Znwj(u32);
#include "m2c_macros.h"
M2C_UNK func_003245A0(); /* extern */
void func_00591B60(void *, s32);             /* extern */
extern f32 D_00635484;
extern M2C_UNK D_006B2588;

M2C_UNK **func_0032D160(s32 arg0) {
    M2C_UNK **temp_s0;
    M2C_UNK **temp_v0;

    temp_s0 = _Znwj(0x50);
    temp_v0 = _Znwj(0x90);
    func_00591B60(temp_v0, arg0);
    func_003245A0(temp_s0, arg0, temp_v0);
    M2C_FIELD(temp_s0, s32 *, 0x38) = (s32) M2C_FIELD(temp_s0, s32 *, 0x2C);
    M2C_FIELD(temp_s0, s32 *, 0x3C) = 0;
    M2C_FIELD(temp_s0, M2C_UNK **, 0) = &D_006B2588;
    M2C_FIELD(temp_s0, s32 *, 0x40) = (s32) (D_00635484 * 26.499998f * 0.016666666f);
    return temp_s0;
}
