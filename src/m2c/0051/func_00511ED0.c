#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0028022C();              /* extern */
s32 func_00281870();                                /* extern */
void *func_00281994();                           /* extern */
void func_0035AB88(void *, s32);                 /* extern */
s32 func_003E5C70();                    /* extern */

s32 func_00511ED0(s32 arg0) {
    u8 sp[0x20];
    void *temp_s1;
    s32 t;

    temp_s1 = func_00281994(func_00281870());
    t = func_003E5C70(arg0, 1);
    func_0035AB88(sp, t);
    func_0028022C(temp_s1, sp);
    return 0;
}
