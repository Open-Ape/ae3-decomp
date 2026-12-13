#include "m2c_ee_packed.h"
#include "common.h"
#include "m2c_macros.h"

extern s128 D_006EDA90;

void func_0027E1C8(void *arg0, s128 arg1, s128 arg2) {
    if (m2c_ee_eq128(arg1, D_006EDA90) != 0) {
        M2C_FIELD(arg0, s128 *, 0x10) = arg2;
    }
}
