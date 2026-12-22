#include "common.h"
#include "m2c_macros.h"

s32 (***func_0032161C())(M2C_UNK);                  /* extern */
s32 func_0033CD44(s32);                             /* extern */
M2C_UNK func_003438A4(s32, M2C_UNK, M2C_UNK);       /* extern */
M2C_UNK func_0035127C(void *, s32);                 /* extern */

void func_00325544(void *arg0) {
    func_003438A4(M2C_FIELD(arg0, s32 *, 0x20), 1, 0);
    func_0035127C(arg0, func_0033CD44(M2C_FIELD(arg0, s32 *, 0x20)));
}
