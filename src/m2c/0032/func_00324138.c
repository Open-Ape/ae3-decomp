#include "common.h"
#include "m2c_macros.h"

s32 func_0029157C();                                /* extern */
M2C_UNK func_00291700(s32, f32);                    /* extern */
s32 (***func_0032161C())(M2C_UNK);                  /* extern */
f32 func_00324184();                                /* extern */
void func_003241C0(void *arg0);                     /* static */

void func_00324138(void *arg0, f32 fparg0) {
    s32 temp_s1;

    M2C_FIELD(arg0, f32 *, 0x18) = fparg0;
    M2C_FIELD(arg0, s32 *, 0x1C) = 0;
    temp_s1 = func_0029157C();
    func_00291700(temp_s1, func_00324184());
    func_003241C0(arg0);
}
