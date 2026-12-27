#include "common.h"
#include "m2c_macros.h"

M2C_UNK mgsCamera_setEye();
M2C_UNK mgsCamera_setLookAt();

/* Sets a named camera at once to the two points that the robot has chosen, without gliding. */
void MGSMetalBody_placeCamera(void *arg0, s128 *arg1) {
    mgsCamera_setEye(arg1, M2C_FIELD(arg0, s128 *, 0x90));
    mgsCamera_setLookAt(arg1, M2C_FIELD(arg0, s128 *, 0xA0));
}
