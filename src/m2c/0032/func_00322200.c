#include "common.h"
#include "m2c_macros.h"

s32 func_00221668(s32);                             /* extern */
s32 (***func_0032161C())(M2C_UNK);                  /* extern */
extern s32 D_0069706C;

void func_00322200(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (func_00221668(arg1) != 0) {
        D_0069706C = arg3;
    }
}
