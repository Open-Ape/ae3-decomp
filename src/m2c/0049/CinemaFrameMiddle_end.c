#include "common.h"
#include "m2c_macros.h"

M2C_UNK ButtonHelp_update(s32);
M2C_UNK CinemaState_construct(M2C_UNK **);
void CinemaState_runPhase(void *, s32);
M2C_UNK **operator_new(M2C_UNK);
s32 buttonHelp_getInstance(M2C_UNK);
extern M2C_UNK **D_006A5A98;

/* Runs the current step in phase 4, the last one, after which the next step takes over, and updates the button help. */
void CinemaFrameMiddle_end(void) {
    M2C_UNK **temp_v0;

    if (D_006A5A98 == NULL) {
        temp_v0 = operator_new(0x14);
        CinemaState_construct(temp_v0);
        D_006A5A98 = temp_v0;
    }
    CinemaState_runPhase(D_006A5A98, 4);
    ButtonHelp_update(buttonHelp_getInstance(0));
}
