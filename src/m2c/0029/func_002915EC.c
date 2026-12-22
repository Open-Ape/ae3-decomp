#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_002ACC6C(void *, s32);                         /* extern */
extern s32 D_006AE478;

void func_002915EC(s32 arg0, s32 arg1) {
    if (D_006AE478 != 0) {
        func_002ACC6C(D_006AE478, arg1);
    }
}
