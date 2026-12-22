#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001043E8();    /* extern */
M2C_UNK func_00104470();         /* extern */
s32 func_00108314();                                /* extern */
s32 func_00108378();                            /* extern */
M2C_UNK func_0010EFE0();       /* extern */
s32 func_00468528();                  /* static */
extern M2C_UNK D_006BD0E8;

void func_00468444(M2C_UNK **arg0) {
    s32 var_t6;

    var_t6 = -1;
    if ((M2C_FIELD(arg0, u8 *, 0x78) == 0) && !(M2C_FIELD(arg0, f32 *, 0x6C) > 0.0f)) {
        var_t6 = M2C_FIELD(arg0, s32 *, 0x60);
    }
    switch (var_t6) {                               /* irregular */
    case 0:
        func_00104470(arg0, 1);
        func_0010EFE0(M2C_FIELD(arg0, M2C_UNK ***, 0xE0), &D_006BD0E8);
        return;
    case 2:
        func_001043E8(arg0, func_00468528(arg0), 1);
        return;
    case 1:
        if (func_00108314() != 0) {
            if (func_00108378(M2C_FIELD(arg0, s128 *, 0xF0)) == 0) {
                func_00104470(arg0, 1);
                return;
            }
            return;
        }
        func_00104470(arg0, 1);
        return;
    }
}
