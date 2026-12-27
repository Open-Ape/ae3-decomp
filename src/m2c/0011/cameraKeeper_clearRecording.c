#include "common.h"
#include "m2c_macros.h"
#include "cinema_clock.h"

void *(***DebugMenuItems_get(s32, s32))(M2C_UNK);
M2C_UNK bzero();
void cameraKeeper_clearTrack();

/* Empties the camera track and the list that says which track is used in each frame; done at the start and before a
 * film is loaded. */
void cameraKeeper_clearRecording(void *arg0) {
    void *var_s0;

    var_s0 = arg0;
    cameraKeeper_clearTrack(var_s0, 0);
    bzero(M2C_FIELD(var_s0, s32 *, 0x48), D_006A59F8->frames);
    return;
}
