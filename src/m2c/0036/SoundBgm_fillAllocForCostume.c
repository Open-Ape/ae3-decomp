#include "common.h"
#include "m2c_macros.h"

s32 SoundBgm_getCostumeMidi();
s32 SoundBgm_getCostumeHd();
M2C_UNK memcpy(s32, s32, M2C_UNK);

/* Copies the instrument header and the notes of a costume's music into the reserved memory blocks. */
void SoundBgm_fillAllocForCostume(s32 arg0, s32 arg1) {
    memcpy(SoundBgm_getCostumeHd(), arg0, 0x1000);
#ifdef VERSION_SCPS_15096
    memcpy(SoundBgm_getCostumeMidi(), arg1, 0x10000);
#else
    memcpy(SoundBgm_getCostumeMidi(), arg1, 0x299B);
#endif
}
