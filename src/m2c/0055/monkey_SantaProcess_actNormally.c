#include "common.h"
#include "m2c_macros.h"
void monkeyBody_findTriangle(void *, s32);
void senses_reset(void **, s32);
s32 monkeyProcess_createNormal(s32, s32, s32, s32, s32);
s32 monkeyTask_update();

/* Last step of the Santa monkey: finds the ground under it, clears its senses and lets it behave like a normal monkey. */
s32 monkey_SantaProcess_actNormally(void *arg0, s32 arg1)
{
    void **temp_t7;
    void **var_v0;

    if (M2C_FIELD(arg0, void ***, 0x10) == NULL) {
        void *owner = M2C_FIELD(arg0, void **, 4);
        monkeyBody_findTriangle(owner, 0);
        senses_reset(M2C_FIELD(owner, void ***, 0x20), 0);
        var_v0 = (void **)monkeyProcess_createNormal((s32)owner, 0, M2C_FIELD(arg0, s32 *, 0x18),
                                        M2C_FIELD(arg0, s32 *, 0x1C), 0);
        temp_t7 = M2C_FIELD(arg0, void ***, 0x10);
        if (temp_t7 != NULL) {
            M2C_FIELD(*temp_t7, void (**)(void **), 4)(temp_t7);
        }
        M2C_FIELD(arg0, void ***, 0x10) = var_v0;
    }
    monkeyTask_update(arg0 + 0x10, arg1, 0, 0U);
    return 0;
}
