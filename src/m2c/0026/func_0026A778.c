#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0();                       /* extern */
M2C_UNK func_00514C74();                         /* extern */
M2C_UNK func_00514CB8();           /* extern */
M2C_UNK func_00514CC8();                         /* extern */
M2C_UNK func_00514D28();                         /* extern */
M2C_UNK func_00514D88();                         /* extern */
M2C_UNK func_00514DF4();                         /* extern */

void func_0026A778(void **arg0) {
    void *var_s1;
    s32 *var_s0;

    var_s1 = *arg0;
    if (var_s1 != NULL) {
        var_s0 = M2C_FIELD(var_s1, s32 **, 0x40);
        if (var_s0 != NULL) {
            s32 a = var_s0[0];
            s32 b = var_s0[1];
            func_00514CB8(a, b, 0);
            func_00514C74(var_s0);
            func_0041A3B0(var_s0);
        }
        var_s0 = M2C_FIELD(var_s1, s32 **, 0x44);
        if (var_s0 != NULL) {
            func_00514CC8(var_s0);
            func_0041A3B0(var_s0);
        }
        var_s0 = M2C_FIELD(var_s1, s32 **, 0x48);
        if (var_s0 != NULL) {
            func_00514D28(var_s0);
            func_0041A3B0(var_s0);
        }
        var_s0 = M2C_FIELD(var_s1, s32 **, 0x4C);
        if (var_s0 != NULL) {
            func_00514D88(var_s0);
            func_0041A3B0(var_s0);
        }
        var_s0 = M2C_FIELD(var_s1, s32 **, 0x50);
        if (var_s0 != NULL) {
            func_00514DF4(var_s0);
            func_0041A3B0(var_s0);
        }
        func_0041A3B0(var_s1);
    }
}
