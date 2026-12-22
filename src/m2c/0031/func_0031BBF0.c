#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0031B7F0();                            /* extern */
s32 (***func_0032161C())(M2C_UNK);                  /* extern */

void func_0031BBF0(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0x10) != 0) {
        func_0031B7F0(arg0);
        M2C_FIELD(arg0, u8 *, 0x10) = 0U;
    }
}
