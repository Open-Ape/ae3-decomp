#include "common.h"
#include "m2c_macros.h"

s32 func_0037A8AC(void **);                         /* extern */
extern s128 D_00718A40;

void func_005DF970(void *arg0, void **arg1) {
    if (func_0037A8AC(arg1) != 0) {
        *M2C_FIELD(*arg1, void **(**)(void **, s128), 8)(arg1, D_00718A40) = arg0;
        M2C_FIELD(arg0, s32 *, 0xE8) = 0;
    }
}
