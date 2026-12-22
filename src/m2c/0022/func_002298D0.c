#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00252CBC();               /* extern */
void *func_00252CD8();                   /* extern */
void *func_00252E1C(void);
M2C_UNK func_0026E704();              /* extern */
M2C_UNK func_0026E7D8();                   /* extern */
M2C_UNK func_0026EA7C();                   /* extern */
s32 func_004ED1D8();                      /* extern */
void func_004ED268(s32 *, u32);
M2C_UNK func_004ED2C4();                  /* extern */

void func_002298D0(s32 **arg0, u32 arg1) {
    u8 sp[0x10];
    s32 *temp_s0;
    void *temp_s2;

    temp_s0 = *arg0;
    temp_s2 = func_00252E1C();
    func_004ED268(temp_s0, arg1);
    if (func_004ED1D8(temp_s0, arg1) != 0) {
        func_004ED2C4(temp_s0, arg1);
        func_0026E704(sp, func_00252CD8(temp_s2, *temp_s0, arg1));
        func_0026EA7C(sp);
        func_0026E7D8(sp);
    }
    func_00252CBC(temp_s2, *temp_s0, arg1);
}
