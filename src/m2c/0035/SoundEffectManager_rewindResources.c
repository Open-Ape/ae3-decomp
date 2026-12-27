#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);

/* Puts the walk through the loaded sets of sounds back to the first one; nothing calls it. */
void SoundEffectManager_rewindResources(void **arg0) {
    M2C_FIELD(*arg0, s32 *, 0x1C) = 0;
}
