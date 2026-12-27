#include "common.h"
#include "m2c_macros.h"

M2C_UNK castKeeper_update();
M2C_UNK CinemaState_construct();
void CinemaState_runPhase(void *, s32);
s32 (***DebugMenuItems_get(s32, s32))(M2C_UNK);
M2C_UNK **operator_new();
extern M2C_UNK **D_006318B8;
extern M2C_UNK **buttonHelp_instance __attribute__((weak));
extern M2C_UNK **D_006A5A98 __attribute__((weak));

/* Runs the current step in phase 3, where steps decide what comes next, then moves the motions of the actors on. */
void CinemaFrameMiddle_step(void) {
    if (D_006A5A98 == NULL) {
        void *p = (void *)operator_new(0x14);
        CinemaState_construct(p);
        D_006A5A98 = p;
    }
    CinemaState_runPhase(D_006A5A98, 3);
    castKeeper_update(D_006318B8);
}
