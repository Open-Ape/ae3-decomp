/* matching device: -fno-schedule-insns for instruction selection and scheduling */
#include "common.h"
#include "m2c_macros.h"
typedef struct { int id; float amount; int count; } Params;
s32 func_0033F41C(s32, Params *);      /* extern */
s32 func_005AC7DC();                                /* extern */

s32 func_005AC77C(void *arg0) {
    s32 temp_v0;
    /* matching device: keep the conditional result in t7 */
    register s32 var_t7 asm("$15");

    temp_v0 = func_005AC7DC(arg0);
    var_t7 = temp_v0;
    asm("" : "+r"(var_t7));
    if (temp_v0 == 0) {
        Params params;
        params.id = 0x1D;
        params.amount = 48.0f;
        params.count = 8;
        var_t7 = func_0033F41C(M2C_FIELD(arg0, s32 *, 0x20), &params);
    }
    asm("" : "+r"(var_t7));
    return var_t7;
}
