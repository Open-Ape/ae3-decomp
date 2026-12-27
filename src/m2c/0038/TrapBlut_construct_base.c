#include "common.h"
#include "m2c_macros.h"

M2C_UNK TrapBlut_start();
M2C_UNK TrapBlut_stop();
s8 *operator_new();
typedef struct { s128 a; s128 b; } S32_3841CC;
void TrapBlutData_construct(void *, S32_3841CC);

/* Makes a command list from the named row of trap_blut.exdb and starts it if wanted; this copy is not used. */
void TrapBlut_construct_base(s8 **arg0, S32_3841CC arg1, u8 arg2) {
    s32 var_s2;
    s8 **var_s1;
    s8 *temp_v0;
    s8 *var_s0;

    var_s1 = arg0;
    var_s2 = arg2;
    var_s0 = operator_new(0x490);
    TrapBlutData_construct(var_s0, arg1);
    *var_s1 = var_s0;
    TrapBlut_parseLines(var_s1);
    TrapBlut_stop(var_s1);
    if (var_s2 != 0) {
        TrapBlut_start(var_s1);
    }
}
