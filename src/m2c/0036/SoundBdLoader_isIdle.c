#include "common.h"
#include "m2c_macros.h"

/* Tells whether no file with samples is waiting to be loaded or is being loaded. */
s32 SoundBdLoader_isIdle(void **arg0) {
    void *temp_t4;
    void *temp_t5;
    void *temp_t6;

    temp_t5 = *arg0;
    temp_t6 = temp_t5 + 0x18;
    temp_t4 = temp_t5 + 8;
    return (((((s32) (M2C_FIELD(temp_t6, s32 *, 0xC) - M2C_FIELD(temp_t4, s32 *, 0xC)) >> 2) - 1) << 7) + ((s32) (M2C_FIELD(temp_t5, s32 *, 0x18) - M2C_FIELD(temp_t6, s32 *, 4)) >> 2) + ((s32) (M2C_FIELD(temp_t4, s32 *, 8) - M2C_FIELD(temp_t5, s32 *, 8)) >> 2)) == 0;
}
