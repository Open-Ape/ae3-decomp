#include "common.h"
#include "m2c_macros.h"

void **func_0020B468();                       /* extern */
s32 func_0020B470();                          /* extern */

void func_00357610(void *arg0) {
    void *temp_s0;

    temp_s0 = arg0 + 0x58;
    if (func_0020B470(temp_s0) != 0) {
        M2C_FIELD(arg0, s128 *, 0x30) = (s128) M2C_FIELD(func_0020B468(temp_s0), s128 *, 0x30);
        M2C_FIELD(M2C_FIELD(arg0, void **, 0), void (**)(void *), 0x38)(arg0);
    }
}
