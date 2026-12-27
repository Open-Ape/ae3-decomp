#include "common.h"
#include "m2c_macros.h"

M2C_UNK SpuCache_updateLoad(s32);
s32 SpuCache_isLoadDone(s32);
M2C_UNK sceGsSyncV(M2C_UNK);
extern s32 D_006981D0;

/* Loads the samples of a piece of music into the cache and the sound memory and waits, picture by picture, until they
 * are there. */
void SpuCache_loadAndWait(void **arg0, s32 arg1, s32 arg2) {
    void *temp_t6;

    temp_t6 = *arg0;
    M2C_FIELD(temp_t6, s32 *, 0x44) = arg2;
    M2C_FIELD(temp_t6, s8 *, 0x3C) = 1;
    M2C_FIELD(temp_t6, s32 *, 0x40) = arg1;
    M2C_FIELD(temp_t6, s8 *, 0x3D) = 0;
    do {
        sceGsSyncV(0);
        SpuCache_updateLoad(D_006981D0);
    } while (SpuCache_isLoadDone(D_006981D0) == 0);
}
