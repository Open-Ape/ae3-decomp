#include "common.h"
#include "m2c_macros.h"

s32 func_00207F84();                                /* extern */
M2C_UNK func_00272798();                         /* extern */
s32 func_002A1988();                                /* extern */
s32 func_002B803C();                             /* extern */
M2C_UNK func_002B81CC();                /* extern */
M2C_UNK func_002D9B78();                            /* extern */
M2C_UNK func_0038BE20();                   /* extern */
M2C_UNK func_0038C638();                         /* extern */
M2C_UNK func_0038C6B4();                         /* extern */
extern u8 D_00635548;
extern s32 D_006925C0;
extern M2C_UNK D_006925C8;
extern s32 D_006925D4;
extern s32 D_006A331C;

void func_0053A728(void *arg0) {
    s32 temp_t7;

    if (func_00207F84() == 0) {
        goto block_3;
    }
    func_002D9B78();
    return;
block_3:
    if (D_00635548 != 0) {
        goto block_13;
    }
    if (D_006925C0 == 0) {
        goto block_6;
    }
    temp_t7 = M2C_FIELD(arg0, s32 *, 4);
    goto block_14;
block_6:
    M2C_FIELD(arg0, s32 *, 4) = 0;
block_8:
    func_0038BE20(&D_006925C8);
    if (func_002A1988() == 0) {
        goto block_12;
    }
    func_0038C638(D_006925D4);
    func_0038C6B4(D_006925D4);
    func_00272798(M2C_FIELD(arg0, s32 *, 4));
    if (func_002B803C(D_006A331C) == 0) {
        goto block_12;
    }
    func_002B81CC(D_006A331C, 1);
    return;
block_12:
block_13:
    return;
block_14:
    M2C_FIELD(arg0, s32 *, 4) = (s32) ((temp_t7 < 0x80) ? (temp_t7 + 1) : 0x80);
    goto block_8;
}
