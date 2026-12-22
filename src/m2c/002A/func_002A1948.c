#include "common.h"
#include "m2c_macros.h"

s32 func_00207F84();                                /* extern */
M2C_UNK func_002D9A9C();                            /* extern */
extern s32 D_006925C0;

void func_002A1948(s32 arg0) {
    if (func_00207F84() != 0) {
        func_002D9A9C();
        return;
    }
    D_006925C0 = arg0;
}
