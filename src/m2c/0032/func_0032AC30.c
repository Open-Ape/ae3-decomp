#include "m2c_ee_packed.h"
#include "common.h"
#include "m2c_macros.h"

extern s128 D_0070C780;

s32 func_0032AC30(void *arg0, s128 arg1, void *arg2) {
    if (m2c_ee_eq128(arg1, D_0070C780) != 0) {
        M2C_FIELD(arg2, s128 *, 0) = (s128) M2C_FIELD(arg0, s128 *, 0x340);
        M2C_FIELD(arg2, s128 *, 0x10) = (s128) M2C_FIELD(arg0, s128 *, 0x350);
        M2C_FIELD(arg2, s128 *, 0x20) = (s128) M2C_FIELD(arg0, s128 *, 0x360);
        M2C_FIELD(arg2, s128 *, 0x30) = (s128) M2C_FIELD(arg0, s128 *, 0x370);
        return 1;
    }
    return 0;
}
