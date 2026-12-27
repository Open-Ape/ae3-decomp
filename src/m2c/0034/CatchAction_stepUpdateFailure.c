#include "common.h"
#include "m2c_macros.h"

M2C_UNK effects_playAt();
M2C_UNK CatchAction_shiftCamera();
M2C_UNK CatchAction_drawBlur();
void *Octaword_fromText(void *, const void *);
f32 Random_nextFloat();
extern M2C_UNK gameRandom;
extern M2C_UNK D_00712F28;

/* Tracks the target and updates the blur until the failure hook returns another state, sometimes adding dust for a
 * special escape. */
s32 CatchAction_stepUpdateFailure(void *arg0) {
    /* matching device: preserve the alignment of the local temporary area. */
    u8 sp[0x30] __attribute__((aligned(16)));
    M2C_UNK *var_s0;
    void *var_s1;

    var_s1 = arg0;
    CatchAction_shiftCamera(arg0);
    CatchAction_drawBlur(var_s1, 0);
    if (M2C_FIELD(var_s1, s32 *, 0x180) == 3) {
        if (Random_nextFloat(&gameRandom) > 0.5f) {
            var_s0 = (void *)(sp + 0x10);
            Octaword_fromText(var_s0, &D_00712F28);
            effects_playAt(sp, var_s0, M2C_FIELD(var_s1, s128 *, 0x30));
        }
    }
    return M2C_FIELD(M2C_FIELD(var_s1, void **, 0), s32 (**)(void *), 0x40)(var_s1);
}
