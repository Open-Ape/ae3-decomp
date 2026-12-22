#include "common.h"
#include "m2c_macros.h"

s32 func_00280190(s32, void *);                     /* extern */
s32 func_00281870();                                /* extern */
s32 func_00281994(s32);                             /* extern */

void func_005D442C(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x58) == 0) {
        M2C_FIELD(arg0, s32 *, 0x58) = func_00280190(func_00281994(func_00281870()), arg0 + 0x60);
    }
}
