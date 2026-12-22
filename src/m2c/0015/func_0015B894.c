#include "common.h"
#include "m2c_macros.h"

s32 func_00159C20();                                /* extern */
M2C_UNK func_0015B4FC();                            /* extern */
M2C_UNK func_0015B664();                            /* extern */
M2C_UNK func_0015B918();   /* extern */
M2C_UNK func_0015B928();                            /* extern */
M2C_UNK func_0015B930();                            /* extern */
M2C_UNK func_00252AE4();                    /* extern */
s32 func_00252E1C();                                /* extern */
extern M2C_UNK (**D_0062E984)();
extern s32 D_00635544;

void func_0015B894(void) {
    s32 temp_s0;

    D_00635544 = 1;
    func_0015B918(0, 1, 1);
    func_0015B928();
    func_0015B664();
    temp_s0 = func_00252E1C();
    func_00252AE4(temp_s0, func_00159C20());
    func_0015B4FC();
    func_0015B930();
    D_00635544 = 2;
}
