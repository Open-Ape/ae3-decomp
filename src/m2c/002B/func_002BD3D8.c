#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_005428BC(void *, s32, s32);            /* extern */
extern void *D_00692720;

void func_002BD3D8(s32 arg0, s32 arg1) {
    if (D_00692720 != NULL) {
        func_005428BC(D_00692720, arg0, arg1);
    }
}
