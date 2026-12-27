#include "common.h"
#include "m2c_macros.h"
s32 monkeyProcess_createNormal();
s32 monkeyTask_update();

/* Last step after the jump: the monkey behaves like a normal one from now on; this step never ends. */
s32 monkey_ShovelProcess_actNormally(void *arg0, s32 arg1)
{
    void **temp_t7;
    void **var_v0;

    if (M2C_FIELD(arg0, void ***, 0x10) == NULL) {
        var_v0 = (void **)monkeyProcess_createNormal(M2C_FIELD(arg0, void **, 4), 0, 0, 0, 0);
        temp_t7 = M2C_FIELD(arg0, void ***, 0x10);
        if (temp_t7 != NULL) {
            M2C_FIELD(*temp_t7, void (**)(void **), 4)(temp_t7);
        }
        M2C_FIELD(arg0, void ***, 0x10) = var_v0;
    }
    monkeyTask_update(arg0 + 0x10, arg1, 0, 0U);
    return 0;
}
