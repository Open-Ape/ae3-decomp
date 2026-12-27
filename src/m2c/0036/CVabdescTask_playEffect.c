#include "common.h"
#include "m2c_macros.h"

s32 CVabdescTask_getVabId();
M2C_UNK Sg2Sep_play(s32, s32, s32, s32);

/* Starts a sound effect of this set, chosen by the number of its group and its number in the group; used by the debug
 * page for instrument sets. */
void CVabdescTask_playEffect(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    Sg2Sep_play(CVabdescTask_getVabId(arg0), arg1, arg2, arg3);
}
