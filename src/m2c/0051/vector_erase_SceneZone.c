#include "common.h"
#include "m2c_macros.h"

M2C_UNK memmove();

/* Removes a range from the list of zones and moves the rest down. */
s32 vector_erase_SceneZone(void *arg0, s32 arg1, s32 arg2) {
    memmove(arg1, arg2, M2C_FIELD(arg0, s32 *, 4) - arg2);
    M2C_FIELD(arg0, s32 *, 4) = (s32) (M2C_FIELD(arg0, s32 *, 4) - (((s32) (arg2 - arg1) >> 2) * 4));
    return arg1;
}
