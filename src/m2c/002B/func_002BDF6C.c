#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0035AB88();        /* extern */
M2C_UNK func_00543B8C();      /* extern */
extern s32 D_006931C8;
extern M2C_UNK D_006F94D8;

void func_002BDF6C(s32 arg0, s32 arg1) {
    u8 sp[0x20];
    if (D_006931C8 == 0) {
        func_0035AB88(sp, &D_006F94D8);
        func_002BDEBC(sp);
    }
    func_00543B8C(D_006931C8, 1, arg0, arg1);
}
