#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_003C8560();                         /* extern */
M2C_UNK Sg2SepSetParam();  /* extern */
s32 func_00403808();                             /* extern */

void func_0035C44C(void *arg0, s32 arg1) {
    if (M2C_FIELD(arg0, u8 *, 0xC) == 0) {
        if (func_00403808(M2C_FIELD(arg0, s32 *, 0x68)) != 0) {
            Sg2SepSetParam(M2C_FIELD(arg0, s32 *, 0x68), 0x40, arg1, 0);
        }
    } else if (M2C_FIELD(arg0, u8 *, 0x80) == 0) {
        func_003C8560(M2C_FIELD(arg0, s32 *, 0x6C), arg1);
    }
}
