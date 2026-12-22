#include "common.h"
#include "m2c_macros.h"

extern void *D_00692720;

void func_002BD438(s32 arg0) {
    if (D_00692720 != NULL) {
        M2C_FIELD(D_00692720, s32 *, 0x14C) = arg0;
    }
}
