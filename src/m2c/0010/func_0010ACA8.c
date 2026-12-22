#include "common.h"
#include "m2c_macros.h"

M2C_UNK (***func_00108280())(M2C_UNK, M2C_UNK);     /* extern */
M2C_UNK func_0010D040(void *);                      /* extern */

void func_0010ACA8(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0xC) = 1;
    func_0010D040(arg0 + 0x10);
    func_0010D040(arg0 + 0xF0);
    func_0010D040(arg0 + 0x1D0);
    M2C_FIELD(arg0, s32 *, 0) = 2;
}
