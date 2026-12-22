#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0028F148(s128 *, s32, s32, f32, f32);  /* extern */
s128 *func_0041B800(M2C_UNK);                       /* extern */
s32 func_00522A34(s128 *, s32);                     /* extern */
M2C_UNK func_00522C48(void *);                      /* extern */
M2C_UNK func_00522C50(s128 *, void *);              /* extern */
extern s128 *D_00691FCC;

void func_0028FA34(s32 arg0, s32 arg1, f32 fparg0, f32 fparg1) {
    u8 sp[0x10];
    s128 *temp_v0;
    s32 temp_v0_2;

    if (D_00691FCC == NULL) {
        temp_v0 = func_0041B800(0xC);
        func_00522C50(temp_v0, sp);
        func_00522C48(sp);
        D_00691FCC = temp_v0;
    }
    temp_v0_2 = func_00522A34(D_00691FCC, arg1);
    if (temp_v0_2 != 0) {
        func_0028F148(func_0041B800(0x14), temp_v0_2, arg0, fparg0, fparg1);
    }
}
