#include "common.h"
#include "m2c_macros.h"

s32 memcmp(void *, void *, s32);
extern M2C_UNK D_007201D0;

/* Checks whether data starts with the mark of a motion file: 0 if so, else error 3. */
s32 I3dMotionData_checkMagic(void *arg0) {
    return (memcmp(arg0, &D_007201D0, 8) == 0) ? 0 : 3;
}
