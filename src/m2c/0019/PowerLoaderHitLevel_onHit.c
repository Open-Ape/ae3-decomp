#include "common.h"
#include "m2c_macros.h"

M2C_UNK enemy_Flash_begin(void *, f32);
M2C_UNK enemy_ActionMachine_dispatch(void *, M2C_UNK);

/* Requests a flash and opens a half-second window, adding half the latest hit amount to the total if the window was
 * already open. */
s32 PowerLoaderHitLevel_onHit(void *arg0) {
    void *temp_t7;

    temp_t7 = M2C_FIELD(arg0, void **, 4);
    M2C_FIELD(temp_t7, s32 *, 0x5BC) = 0;
    enemy_Flash_begin(temp_t7 + 0x59C, 0.5f);
    enemy_ActionMachine_dispatch(M2C_FIELD(arg0, void **, 4) + 0x5C0, 3);
    if (M2C_FIELD(arg0, f32 *, 8) > 0.0f) {
        M2C_FIELD(arg0, f32 *, 0xC) = (f32) (M2C_FIELD(arg0, f32 *, 0xC) + (M2C_FIELD(M2C_FIELD(arg0, void **, 4), f32 *, 0x340) * 0.5f));
    }
    M2C_FIELD(arg0, f32 *, 8) = 0.5f;
    return 0;
}
