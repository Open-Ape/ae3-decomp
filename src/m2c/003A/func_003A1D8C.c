#include "m2c_ee_packed.h"
#include "common.h"
#include "m2c_macros.h"

extern s128 D_0071FAB0;

s32 func_003A1D8C(void *arg0, s128 arg1, void *arg2) {
    void *temp_t6;

    if (m2c_ee_eq128(arg1, D_0071FAB0) != 0) {
        temp_t6 = M2C_FIELD(arg0, void **, 0xA30);
        M2C_FIELD(arg2, s128 *, 0) = (s128) M2C_FIELD(temp_t6, s128 *, 0x50);
        M2C_FIELD(arg2, s128 *, 0x10) = (s128) M2C_FIELD(temp_t6, s128 *, 0x60);
        M2C_FIELD(arg2, s128 *, 0x20) = (s128) M2C_FIELD(temp_t6, s128 *, 0x70);
        M2C_FIELD(arg2, s128 *, 0x30) = (s128) M2C_FIELD(temp_t6, s128 *, 0x80);
        return 1;
    }
    return 0;
}
