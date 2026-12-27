#include "common.h"
#include "m2c_macros.h"

M2C_UNK enemy_Flash_begin(void *, f32);
M2C_UNK enemy_ActionMachine_dispatch(void *, M2C_UNK);

/* Starts a half-second flash, adds half the hit strength during an open window and resets the window to half a second. */
s32 enemy_MonkeyUfoHitLevel_onHit(void *arg0) {
    void *temp_t7;

    temp_t7 = M2C_FIELD(arg0, void **, 4);
    M2C_FIELD(temp_t7, s32 *, 0x634) = 0;
    enemy_Flash_begin(temp_t7 + 0x614, 0.5f);
    enemy_ActionMachine_dispatch(M2C_FIELD(arg0, void **, 4) + 0x638, 3);
    if (M2C_FIELD(arg0, f32 *, 8) > 0.0f) {
        M2C_FIELD(arg0, f32 *, 0xC) = (f32) (M2C_FIELD(arg0, f32 *, 0xC) + (M2C_FIELD(M2C_FIELD(arg0, void **, 4), f32 *, 0x340) * 0.5f));
    }
    M2C_FIELD(arg0, f32 *, 8) = 0.5f;
    return 0;
}
