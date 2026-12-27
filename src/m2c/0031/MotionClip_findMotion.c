#include "common.h"
#include "m2c_macros.h"

s32 motion_findByName();
s32 (***playerCamera_findInterface())(M2C_UNK);

/* Looks up the number of the motion by its name and keeps it. */
void MotionClip_findMotion(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x2C) = motion_findByName(arg0);
}
