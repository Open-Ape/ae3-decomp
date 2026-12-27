#include "common.h"
#include "m2c_macros.h"

void **_Znwj(M2C_UNK);
s32 monkeyProcess_update(void **, s32);
M2C_UNK monkey_RouteSpinProcess_construct(void **, s32, s32);

/* Step of a route for the action !spin: lets the monkey turn around itself until something else stops it. */
s32 monkey_RouteProcess_spin(void *arg0, s32 arg1) {
    s32 var_s2;
    void **temp_t7;
    void **temp_v0;
    void **var_s1;
    void *var_s0;

    var_s0 = arg0;
    var_s2 = arg1;
    if (M2C_FIELD(var_s0, void ***, 0x10) == NULL) {
        temp_v0 = _Znwj(0x40);
        var_s1 = temp_v0;
        monkey_RouteSpinProcess_construct(temp_v0, M2C_FIELD(var_s0, s32 *, 4), M2C_FIELD(var_s0, s32 *, 0x20));
        temp_t7 = M2C_FIELD(var_s0, void ***, 0x10);
        if (temp_t7 != NULL) {
            M2C_FIELD(*temp_t7, void (**)(void **), 4)(temp_t7);
        }
        M2C_FIELD(var_s0, void ***, 0x10) = var_s1;
    }
    return monkeyProcess_update(M2C_FIELD(var_s0, void ***, 0x10), var_s2);
}
