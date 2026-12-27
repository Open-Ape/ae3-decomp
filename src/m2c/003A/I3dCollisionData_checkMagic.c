#include "common.h"
#include "m2c_macros.h"

s32 memcmp(void *, void *, s32);
extern M2C_UNK D_007201D8;

/* Probably checks whether data starts with the mark of a collision file: 0 if so, else error 3. */
s32 I3dCollisionData_checkMagic(void *arg0) {
    return (memcmp(arg0, &D_007201D8, 8) == 0) ? 0 : 3;
}
