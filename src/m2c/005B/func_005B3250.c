#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0020B3B8();                      /* extern */
M2C_UNK func_00356BB4();                     /* extern */
M2C_UNK func_0041A3B0();                      /* extern */
extern s32 D_006B3BA8;
extern s32 D_006B3D50;

static inline __attribute__((always_inline)) void destroy(s32 **arg0, int release) {
    s32 **var_s0;

    *arg0 = &D_006B3D50;
    var_s0 = arg0;
    func_00356BB4(arg0, 0);
    *var_s0 = &D_006B3BA8;
    func_0020B3B8((u8 *)var_s0 + 0x60);
    if (release)
        func_0041A3B0(var_s0);
    return;
}

void func_005B3208(s32 **arg0) {
    destroy(arg0, 0);
}

void func_005B3250(s32 **arg0) {
    destroy(arg0, 1);
}
