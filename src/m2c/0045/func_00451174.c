#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0026AF54(s32, f32);                    /* extern */
M2C_UNK func_0026AF80(s32, u8);                     /* extern */
s32 func_00450C98();                                /* extern */
s32 func_00451C14(void *);                          /* extern */

void func_00451174(void *arg0) {
    s32 temp_v0;

    M2C_FIELD(arg0, u8 *, 0x31) = 1U;
    if (func_00450C98(arg0) != 0) {
        temp_v0 = func_00451C14(arg0);
        func_0026AF80(temp_v0, M2C_FIELD(arg0, u8 *, 0x31));
        func_0026AF54(temp_v0, 0.5f);
    }
}
