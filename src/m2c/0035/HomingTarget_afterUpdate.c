#include "common.h"
#include "m2c_macros.h"

extern f32 game_pictureTime;

/* Tracks seconds since the sight appeared so the cowboy laser can favor a target marked less than 0.2 seconds ago. */
void HomingTarget_afterUpdate(void *arg0) {
    M2C_FIELD(arg0, f32 *, 0x70) = (f32) (M2C_FIELD(arg0, f32 *, 0x70) + game_pictureTime);
}
