#include "common.h"
#include "m2c_macros.h"

s32 func_0020C5D8();                                /* extern */
M2C_UNK func_00281288(s32);                         /* extern */
s32 func_00281870();                                /* extern */
s32 func_00281994(s32);                             /* extern */
extern u8 D_00635548;

void func_004E02F8(void) {
    if ((D_00635548 == 0) && (func_0020C5D8() != 0)) {
        func_00281288(func_00281994(func_00281870()));
    }
}
