#include "common.h"
#include "m2c_macros.h"

M2C_UNK *operator_new();
extern M2C_UNK *D_00698020;

/* Makes the empty list of loaded music data when the sound system starts. */
void loadedMusicBanks_create(void) {
    u8 scratch[16];
    M2C_UNK *temp_v0;

    temp_v0 = operator_new(0xC);
    temp_v0[1] = 0;
    D_00698020 = temp_v0;
    M2C_FIELD(temp_v0, s32 *, 8) = 0;
    temp_v0[0] = 0;
    return;
}
