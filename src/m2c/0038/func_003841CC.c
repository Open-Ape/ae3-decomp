#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0038417C();                       /* extern */
M2C_UNK func_003841A8();                       /* extern */
s8 *func_0041B800();             /* extern */
typedef struct { s128 a; s128 b; } S32_3841CC;
void func_00617258(void *, S32_3841CC);                /* extern */

void func_003841CC(s8 **arg0, S32_3841CC arg1, u8 arg2) {
    s32 var_s2;
    s8 **var_s1;
    s8 *temp_v0;
    s8 *var_s0;

    var_s1 = arg0;
    var_s2 = arg2;
    var_s0 = func_0041B800(0x490);
    func_00617258(var_s0, arg1);
    *var_s1 = var_s0;
    func_00383E0C(var_s1);
    func_003841A8(var_s1);
    if (var_s2 != 0) {
        func_0038417C(var_s1);
    }
}
