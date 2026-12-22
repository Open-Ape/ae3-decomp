#include "common.h"
#include "m2c_macros.h"

void *func_0036F1EC();                        /* extern */

s32 func_00241140(void **arg0, void *arg1, void *arg2, void *arg3, s32 arg4) {
    void *temp_s0;
    void *temp_v0;

    temp_s0 = *arg0;
    temp_v0 = func_0036F1EC(temp_s0);
    M2C_FIELD(temp_v0, void **, 0x64) = NULL;
    M2C_FIELD(temp_v0, s128 *, 0) = (s128) M2C_FIELD(arg1, s128 *, 0);
    M2C_FIELD(temp_v0, void **, 0x64) = (void *) M2C_FIELD(temp_s0, void **, 0x10);
    M2C_FIELD(temp_v0, s128 *, 0x10) = (s128) M2C_FIELD(arg1, s128 *, 0x10);
    M2C_FIELD(temp_s0, void **, 0x10) = temp_v0;
    M2C_FIELD(temp_v0, s32 *, 0x60) = (s32) (arg4);
    M2C_FIELD(temp_v0, s128 *, 0x20) = (s128) M2C_FIELD(arg2, s128 *, 0);
    M2C_FIELD(temp_v0, s128 *, 0x30) = (s128) M2C_FIELD(arg2, s128 *, 0x10);
    M2C_FIELD(temp_v0, s128 *, 0x40) = (s128) M2C_FIELD(arg3, s128 *, 0);
    M2C_FIELD(temp_v0, s128 *, 0x50) = (s128) M2C_FIELD(arg3, s128 *, 0x10);
    return 1;
}
