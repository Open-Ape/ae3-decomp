#include "common.h"
#include "m2c_macros.h"

void *func_00344E88();                           /* extern */

void func_0034BDF8(void *arg0, void *arg1) {
    void *temp_v0;

    temp_v0 = func_00344E88(M2C_FIELD(arg0, s32 *, 0x6C));
    M2C_FIELD(arg1, s128 *, 0) = (s128) M2C_FIELD(temp_v0, s128 *, 0);
    M2C_FIELD(arg1, s128 *, 0x10) = (s128) M2C_FIELD(temp_v0, s128 *, 0x10);
    M2C_FIELD(arg1, s128 *, 0x20) = (s128) M2C_FIELD(temp_v0, s128 *, 0x20);
    M2C_FIELD(arg1, s128 *, 0x30) = (s128) M2C_FIELD(temp_v0, s128 *, 0x30);
}
