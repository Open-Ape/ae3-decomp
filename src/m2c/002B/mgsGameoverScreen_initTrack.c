#include "common.h"
#include "m2c_macros.h"

s32 Layout_findPictureOrFirst(s32, M2C_UNK *);

/* Prepares the animation record of one picture: finds the picture by its name in the layout and starts at frame 0. */
void mgsGameoverScreen_initTrack(void *arg0, s32 arg1, M2C_UNK *arg2, s32 arg3) {
    s32 temp_v0;

    temp_v0 = Layout_findPictureOrFirst(arg1, arg2);
    M2C_FIELD(arg0, s32 *, 4) = arg3;
    M2C_FIELD(arg0, s32 *, 0) = temp_v0;
    M2C_FIELD(arg0, s32 *, 8) = 0;
}
