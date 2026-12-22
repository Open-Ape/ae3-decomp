#include "common.h"
#include "m2c_macros.h"

extern void *D_00692720;

void func_002BD450(s128 arg0, s128 arg1, s128 arg2) {
    if (D_00692720 != NULL) {
        M2C_FIELD(D_00692720, s128 *, 0xC0) = arg0;
        M2C_FIELD(D_00692720, s128 *, 0xD0) = arg1;
        M2C_FIELD(D_00692720, s128 *, 0xE0) = arg2;
    }
}
