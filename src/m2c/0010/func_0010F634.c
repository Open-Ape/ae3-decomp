#include "common.h"
#include "m2c_macros.h"

s32 func_0023CE90();                             /* extern */

void *func_0010F634(void *arg0, void *arg1, s32 arg2) {
    void *temp_t6;

    temp_t6 = func_0023CE90(M2C_FIELD(M2C_FIELD(arg1, void **, 0x1C), s32 *, 0xFC)) + (arg2 << 6);
    M2C_FIELD(arg0, s128 *, 0) = (s128) M2C_FIELD(temp_t6, s128 *, 0);
    M2C_FIELD(arg0, s128 *, 0x10) = (s128) M2C_FIELD(temp_t6, s128 *, 0x10);
    M2C_FIELD(arg0, s128 *, 0x20) = (s128) M2C_FIELD(temp_t6, s128 *, 0x20);
    M2C_FIELD(arg0, s128 *, 0x30) = (s128) M2C_FIELD(temp_t6, s128 *, 0x30);
    return arg0;
}
