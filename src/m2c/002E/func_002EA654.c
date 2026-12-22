#include "common.h"
#include "m2c_macros.h"

extern void *D_00693D28;

void func_002EA654(s32 arg0) {
    if (D_00693D28 != NULL) {
        M2C_FIELD(D_00693D28, s32 *, 0x70C) = arg0;
    }
}
