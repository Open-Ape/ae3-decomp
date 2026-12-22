#include "common.h"
#include "m2c_macros.h"

M2C_UNK **func_002C4FD8();   /* static */
extern void *D_00693A1C;

void func_002C3330(s128 arg0, s32 arg1) {
    if (D_00693A1C != NULL) {
        func_002C4FD8(M2C_FIELD(D_00693A1C, s32 *, 0x29C), arg0, arg1);
    }
}
