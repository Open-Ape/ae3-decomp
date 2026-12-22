#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_002478EC();                   /* extern */
M2C_UNK func_00247F38();           /* extern */
M2C_UNK func_00248B10();          /* extern */
M2C_UNK func_002564AC();            /* extern */
s32 func_00268AA4();                             /* extern */
M2C_UNK func_00441F40();                      /* extern */
extern s8 D_0072C6C8;
extern M2C_UNK D_0072C6E0;

void func_002C7ADC(void *arg0, s32 arg1) {
    u8 sp[0x40];
    s32 temp_s0;

    temp_s0 = func_00268AA4(M2C_FIELD(arg0, s32 *, 0x204));
    func_00441F40(sp);
    func_002564AC(temp_s0, arg1, sp);
    if (D_0072C6C8 == 0) {
        func_002478EC(&D_0072C6E0);
        D_0072C6C8 = 1;
    }
    func_00248B10(&D_0072C6E0, 1);
    func_00247F38(&D_0072C6E0, sp);
}
