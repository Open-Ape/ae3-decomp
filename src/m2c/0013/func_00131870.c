#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00252CA4();               /* extern */
M2C_UNK func_00252CBC();               /* extern */
void *func_00252CD8();                   /* extern */
s32 func_00252E1C();                                /* extern */
M2C_UNK func_0026E704();              /* extern */
M2C_UNK func_0026E7D8();                   /* extern */
M2C_UNK func_0026EA7C();                   /* extern */
extern M2C_UNK (**D_0062E984)();

void func_00131870(void *arg0, s32 arg1) {
    u8 sp[0x10];
    s32 temp_s1;
    s32 temp_t6;
    s32 temp_v0;

    temp_v0 = func_00252E1C();
    temp_t6 = M2C_FIELD(arg0, s32 *, 0);
    temp_s1 = temp_v0;
    if (temp_t6 != 1) {
        if (temp_t6 == 2) {
            func_0026E704(sp, func_00252CD8(temp_v0, M2C_FIELD(arg0, s32 *, 4), M2C_FIELD(arg0, s32 *, 8)));
            func_0026EA7C(sp);
            func_00252CBC(temp_s1, M2C_FIELD(arg0, s32 *, 4), M2C_FIELD(arg0, s32 *, 8));
            func_0026E7D8(sp);
        }
        M2C_FIELD(arg0, s32 *, 8) = arg1;
        func_00252CA4(temp_s1, M2C_FIELD(arg0, s32 *, 4), arg1);
        M2C_FIELD(arg0, s32 *, 0) = 1;
    }
}
