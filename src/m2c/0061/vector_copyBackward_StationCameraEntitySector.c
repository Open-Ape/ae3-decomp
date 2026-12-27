#include "common.h"
#include "m2c_macros.h"

M2C_UNK memmove(s32, s32, s32);

/* Moves pointers to sectors towards the end of the list to make room for a new one. */
s32 vector_copyBackward_StationCameraEntitySector(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_s0;
    s32 temp_t7;

    temp_t7 = ((s32) (arg1 - arg0) >> 2) * 4;
    temp_s0 = arg2 - temp_t7;
    memmove(temp_s0, arg0, temp_t7);
    return temp_s0;
}
