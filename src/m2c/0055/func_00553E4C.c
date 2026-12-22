#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_002478EC(M2C_UNK *);                   /* extern */
M2C_UNK func_00248728(M2C_UNK *, s32);              /* extern */
M2C_UNK func_00288798();                            /* extern */
extern void *D_00649434;
extern s8 D_0072C6C8;
extern M2C_UNK D_0072C6E0;

void func_00553E4C(void) {
    s32 temp_s0;

    func_00288798();
    temp_s0 = M2C_FIELD(D_00649434, s32 *, 0x28);
    if (D_0072C6C8 == 0) {
        func_002478EC(&D_0072C6E0);
        D_0072C6C8 = 1;
    }
    func_00248728(&D_0072C6E0, temp_s0);
}
