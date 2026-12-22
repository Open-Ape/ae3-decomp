#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00376340();                    /* extern */
s32 func_0037A8AC();                             /* extern */
extern s128 D_00718280;

void func_005D9A50(void **arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (func_0037A8AC(arg1) != 0) {
        func_00376340(M2C_FIELD(*arg0, s32 (**)(void **, s128), 8)(arg0, D_00718280), arg3);
    }
}
