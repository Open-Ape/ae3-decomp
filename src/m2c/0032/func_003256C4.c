#include "m2c_ee_packed.h"
#include "common.h"
#include "m2c_macros.h"

s32 func_00221668(s32);                             /* extern */
s32 func_0034C48C(void *, s32);                     /* extern */
s32 func_0034C4F4(void *, s32);                     /* extern */
M2C_UNK func_0035127C(void *, s32);                 /* extern */
extern s128 D_00709C90;

void func_003256C4(void *arg0, s32 arg1, s32 arg2) {
    s32 var_v0;
    void *temp_s0;

    temp_s0 = M2C_FIELD(arg0, void **, 0x20);
    if (m2c_ee_eq128(M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s128 *, 0x10), D_00709C90) != 0) {

    } else if (func_00221668(arg1) != 0) {
        if (M2C_FIELD(temp_s0, s32 *, 0x830) > 0) {

        } else {
            if (M2C_FIELD(temp_s0, s32 *, 0x48C) & 0x8000) {
                return;
            }
            var_v0 = func_0034C4F4(temp_s0, arg2);
            func_0035127C(arg0, var_v0);
        }
    } else {
        var_v0 = func_0034C48C(temp_s0, arg2);
        func_0035127C(arg0, var_v0);
    }
}
