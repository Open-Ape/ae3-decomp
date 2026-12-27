#include "common.h"
#include "m2c_macros.h"

M2C_UNK CinemaState_construct();
void CinemaState_runPhase(void *, s32);
s32 (***DebugMenuItems_get(s32, s32))(M2C_UNK);
M2C_UNK **operator_new();
extern M2C_UNK **buttonHelp_instance __attribute__((weak));
extern M2C_UNK **D_006A5A98 __attribute__((weak));

/* Runs the current step of the film mode in phase 0, the first of each frame, where the memory card steps let the card
 * work go on. */
void CinemaFrameMiddle_begin(void) {
    if (D_006A5A98 == NULL) {
        void *p = (void *)operator_new(0x14);
        CinemaState_construct(p);
        D_006A5A98 = p;
    }
    CinemaState_runPhase(D_006A5A98, 0);
}
