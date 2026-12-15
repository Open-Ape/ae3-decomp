#include "common.h"
#include "m2c_macros.h"
void func_0035AB88();           /* extern */
f32 func_0037A6E4();                             /* extern */
void func_0037D820();              /* extern */
extern M2C_UNK D_00718F70;

_Bool func_005E2F9C(void *arg0) {
    s128 name[2];
    if (func_0037A6E4(arg0 + 0x1B0) > 0.5f) {
        M2C_FIELD(arg0, s32 *, 0x1B0) = 0;
        M2C_FIELD(arg0, s8 *, 0x1B4) = 1;
        func_0035AB88(name, &D_00718F70);
        func_0037D820(arg0 + 0x1A8, name);
        return 1;
    }
    return 0;
}
