#include "common.h"
#include "m2c_macros.h"

typedef f32 (*Handler)(f32);
Handler func_0016507C(u32);
s32 func_00165150(s8 *);
s32 func_001659B8(s8 *, s8 *, M2C_UNK *);
M2C_UNK func_0016F1F8(M2C_UNK *, s8 *);
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);
extern M2C_UNK D_006CDC18;
extern M2C_UNK D_006CDC20;

s32 func_00165BD4(void *arg0, void *arg1) {
    u8 sp[0x40];
    Handler *temp_s0;
    s32 temp_v0;
    s32 var_v0;

    M2C_FIELD(arg1, s8 **, 0x20) = &M2C_FIELD(arg1, s8 **, 0x20)[func_001659B8(M2C_FIELD(arg1, s8 **, 0x20), sp, &D_006CDC18)];
    temp_v0 = func_00165150(sp);
    if (temp_v0 == -1) {
        func_0016F1F8(&D_006CDC20, sp);
        var_v0 = 0;
    } else {
        temp_s0 = M2C_FIELD(arg0, Handler **, 0x38);
        *temp_s0 = func_0016507C(temp_v0);
        var_v0 = 1;
    }
    return var_v0;
}
