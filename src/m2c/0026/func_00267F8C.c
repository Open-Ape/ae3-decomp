#include "common.h"
#include "m2c_macros.h"

s32 func_00267F8C(void *arg0, void *arg1) {
    void *temp_t6;

    temp_t6 = M2C_FIELD(arg0, void **, 0xFC);
    M2C_FIELD(arg0, s128 *, 0x50) = (s128) M2C_FIELD(arg1, s128 *, 0);
    M2C_FIELD(arg0, s128 *, 0x60) = (s128) M2C_FIELD(arg1, s128 *, 0x10);
    M2C_FIELD(arg0, s128 *, 0x70) = (s128) M2C_FIELD(arg1, s128 *, 0x20);
    M2C_FIELD(arg0, s128 *, 0x80) = (s128) M2C_FIELD(arg1, s128 *, 0x30);
    if (temp_t6 != NULL) {
        M2C_FIELD(temp_t6, s128 *, 0x80) = (s128) M2C_FIELD(arg1, s128 *, 0);
        M2C_FIELD(temp_t6, s128 *, 0x90) = (s128) M2C_FIELD(arg1, s128 *, 0x10);
        M2C_FIELD(temp_t6, s128 *, 0xA0) = (s128) M2C_FIELD(arg1, s128 *, 0x20);
        M2C_FIELD(temp_t6, s128 *, 0xB0) = (s128) M2C_FIELD(arg1, s128 *, 0x30);
    }
    return 1;
}
