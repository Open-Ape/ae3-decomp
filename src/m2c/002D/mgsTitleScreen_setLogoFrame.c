#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);

/* Puts logo and copyright line to a frame of their animation; skips their opening if the player presses start early. */
void mgsTitleScreen_setLogoFrame(s32 arg0, s32 arg1, void *arg2, s32 arg3) {
    M2C_FIELD(arg2, s32 *, 0x18) = arg3;
    M2C_FIELD(arg2, s32 *, 8) = arg3;
}
