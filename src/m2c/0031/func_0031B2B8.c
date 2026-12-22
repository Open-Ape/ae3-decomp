#include "common.h"
#include "m2c_macros.h"

s32 func_0031B328(void *, f32);                                /* extern */
s32 func_0031B58C(void *);                          /* extern */
s32 (***func_0032161C())(M2C_UNK);                  /* extern */

void func_0031B2B8(void *arg0, f32 argf0) {
    if ((M2C_FIELD(arg0, u8 *, 0x150) != 0) && (M2C_FIELD(arg0, s32 *, 0x144) >= 0) && ((M2C_FIELD(M2C_FIELD(arg0, void **, 0x148), s32 *, 0x40) == 0) || (M2C_FIELD(arg0, u8 *, 0x151) != 0)) && (func_0031B328(arg0, argf0) == 0) && (func_0031B58C(arg0) == 0)) {
        M2C_FIELD(arg0, u8 *, 0x151) = 0U;
    }
}
