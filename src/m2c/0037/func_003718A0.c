#include "common.h"
#include "m2c_macros.h"

void *func_0041B800();                 /* extern */

void func_003718A0(void *arg0, void *arg1) {
    M2C_FIELD(arg0, s128 *, 0x10) = (s128) M2C_FIELD(arg1, s128 *, 0);
    M2C_FIELD(arg0, s128 *, 0x20) = (s128) M2C_FIELD(arg1, s128 *, 0x10);
    M2C_FIELD(arg0, void **, 0) = func_0041B800(1);
}
