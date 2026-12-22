#include "common.h"
#include "m2c_macros.h"

s32 (***func_0015DCDC(s32, s32))(M2C_UNK);          /* extern */
#ifdef VERSION_SCPS_15096
s128 func_0044BD80(s128, s32, f32);
#else
s128 func_0044BD80(); /* extern */
#endif
void func_004967D4();                     /* static */
void func_004969D0();                     /* static */
M2C_UNK func_00496AC4();                            /* static */

#ifdef VERSION_SCPS_15096
typedef struct { s128 *vector; s32 index; } Lane;
void func_0044BDCC(Lane *, s128 *, s32);
f32 func_0044BD5C(s128, s32);

void func_00496748(void *arg0) {
    Lane current, dest, from, low;
    s128 *pos;
    s32 above;
    u8 active;

    switch (M2C_FIELD(arg0, s32 *, 0x58)) {
    case 0:
        break;
    case 1:
        pos = arg0 + 0xF0;
        current.vector = pos;
        current.index = 0;
        above = M2C_FIELD(arg0, f32 *, 0x138) < func_0044BD5C(*current.vector, current.index);
        if ((u8)above) {
            s128 *out;
            func_0044BDCC(&dest, pos, 0);
            func_0044BDCC(&from, pos, 0);
            f32 x = func_0044BD5C(*from.vector, from.index) - 0.5f;
            out = dest.vector;
            *out = func_0044BD80(*out, dest.index, x);
        } else {
            func_0044BDCC(&low, pos, 0);
            s128 *out = low.vector;
            f32 x = M2C_FIELD(arg0, f32 *, 0x138);
            s128 v = *out;
            s32 index = low.index;
            *out = func_0044BD80(v, index, x);
        }
        break;
    case 2:
        func_004969D0(arg0);
        break;
    case 3:
        func_00496AC4(arg0);
        break;
    }
    active = M2C_FIELD(arg0, u8 *, 0x134);
    M2C_FIELD(arg0, u8 *, 0x135) = active;
    M2C_FIELD(arg0, u8 *, 0x134) = 0;
}
#else
void func_00496748(void *arg0) {
    s32 temp_t6;
    u8 temp_t7;
    void *var_s0;

    var_s0 = arg0;
    temp_t6 = M2C_FIELD(arg0, s32 *, 0x58);
    if (temp_t6 == 1) {
        goto block_7;
    }
    if (temp_t6 < 2) {
        goto block_4;
    }
    if (temp_t6 == 2) {
        goto block_6;
    }
    if (temp_t6 == 3) {
        goto block_5;
    }
block_4:
    temp_t7 = M2C_FIELD(var_s0, u8 *, 0x134);
    M2C_FIELD(var_s0, u8 *, 0x135) = temp_t7;
    M2C_FIELD(var_s0, u8 *, 0x134) = 0U;
    return;
block_5:
    func_00496AC4();
    goto block_4;
block_6:
    func_004969D0();
    goto block_4;
block_7:
    func_004967D4();
    goto block_4;
}
#endif
