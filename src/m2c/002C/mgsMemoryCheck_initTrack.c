#include "common.h"
#include "m2c_macros.h"

s32 Layout_findPictureOrFirst(s32, M2C_UNK *);

/* Looks up one picture of the question layout by name and notes its number, the length of its animation in frames and
 * the start frame. */
void mgsMemoryCheck_initTrack(void *arg0, s32 arg1, M2C_UNK *arg2, s32 arg3) {
    s32 temp_v0;

    temp_v0 = Layout_findPictureOrFirst(arg1, arg2);
    M2C_FIELD(arg0, s32 *, 4) = arg3;
    M2C_FIELD(arg0, s32 *, 0) = temp_v0;
    M2C_FIELD(arg0, s32 *, 8) = 0;
}
