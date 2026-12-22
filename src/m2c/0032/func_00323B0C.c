#include "common.h"
#include "m2c_macros.h"

s32 func_002B803C(s32);                             /* extern */
s32 (***func_0032161C())(M2C_UNK);                  /* extern */
extern s32 D_006A331C;

s32 func_00323B0C(void) {
    return func_002B803C(D_006A331C) == 2;
}
