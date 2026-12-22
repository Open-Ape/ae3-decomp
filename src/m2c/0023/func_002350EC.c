#include "common.h"
#include "m2c_macros.h"

void *func_004F2090();                /* extern */
extern void *D_00649090;

void func_002350EC(void *arg0) {
    void *temp_s0;
    void *temp_v0;

    temp_s0 = D_00649090;
    M2C_FIELD(temp_s0, s128 *, 0x470) = (s128) M2C_FIELD(arg0, s128 *, 0);
    M2C_FIELD(temp_s0, s128 *, 0x480) = (s128) M2C_FIELD(arg0, s128 *, 0x10);
    temp_v0 = func_004F2090(temp_s0, arg0);
    M2C_FIELD(temp_s0, s128 *, 0x420) = (s128) M2C_FIELD(temp_v0, s128 *, 0x20);
    M2C_FIELD(temp_s0, s128 *, 0x430) = (s128) M2C_FIELD(temp_v0, s128 *, 0x30);
    M2C_FIELD(temp_s0, s128 *, 0x440) = (s128) M2C_FIELD(temp_v0, s128 *, 0x40);
    M2C_FIELD(temp_s0, s128 *, 0x450) = (s128) M2C_FIELD(temp_v0, s128 *, 0x50);
    M2C_FIELD(temp_s0, s128 *, 0x460) = (s128) M2C_ERROR(/* unknown instruction: por $t7, $zero, $zero */);
}
