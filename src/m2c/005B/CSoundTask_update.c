#include "common.h"
#include "m2c_macros.h"

/* Counts the pictures since the sound task was made; the real work is done by Sound_update. */
void CSoundTask_update(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x18) = (s32) (M2C_FIELD(arg0, s32 *, 0x18) + 1);
}
