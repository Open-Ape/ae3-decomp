#include "common.h"
#include "m2c_macros.h"
s32 func_0033CF44(void *);
typedef struct { int id; float amount; int count; } Params;
s32 func_0033F41C(void *, Params *);

s32 func_005A8B50(void *arg0) {
    s32 temp_v0;
    /* matching device: keep the conditional result in t7 */
    register s32 var_t7 asm("$15");

    Params params;
    params.id = 0x3D;
    params.amount = 25.0f;
    params.count = 4;
    void *owner = M2C_FIELD(arg0, void **, 0x20);
    temp_v0 = func_0033F41C(owner, &params);
    /* matching device: reserve t6 across this operation */
    __asm__ volatile ("" ::: "$14");
    var_t7 = temp_v0;
    if (temp_v0 == 0) {
        var_t7 = func_0033CF44(arg0);
    }
    asm("" : "+r"(var_t7));
    return var_t7;
}
