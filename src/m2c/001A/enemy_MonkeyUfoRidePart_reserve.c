#include "common.h"
#include "m2c_macros.h"

/* Reserves the UFO only if it is active, unreserved and dormant. */
s32 enemy_MonkeyUfoRidePart_reserve(void *arg0) {
    void **temp_t7;
    void *temp_t6;

    temp_t6 = M2C_FIELD(arg0, void **, 4);
    if (!M2C_FIELD(temp_t6, u8 *, 0x712)) goto fail;
    if (M2C_FIELD(temp_t6, u8 *, 0x710)) return 0;
    temp_t7 = M2C_FIELD(temp_t6, void ***, 4);
    if (M2C_FIELD(*temp_t7, s32 (**)(void **), 8)(temp_t7) == 5) goto success;
fail:
    return 0;
success:
    M2C_FIELD(M2C_FIELD(arg0, void **, 4), s8 *, 0x710) = 1;
    return 1;
}
