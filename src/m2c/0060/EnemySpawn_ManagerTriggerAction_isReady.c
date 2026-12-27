#include "common.h"
#include "m2c_macros.h"

extern f32 game_pictureTime;

/* True when the trigger of the leading spawner is on and its delay has run down in seconds. */
s32 EnemySpawn_ManagerTriggerAction_isReady(s32 arg0, void *arg1) {
    f32 temp_f0;
    s32 var_v0;
    void *temp_t5;

    temp_t5 = M2C_FIELD(arg1, void **, 0xC0);
    if (temp_t5 != NULL) {
        if (M2C_FIELD(temp_t5, u8 *, 4) == 1) {
            temp_f0 = M2C_FIELD(arg1, f32 *, 0xCC) - game_pictureTime;
            M2C_FIELD(arg1, f32 *, 0xCC) = temp_f0;
            if (temp_f0 < 0.0f) {
                M2C_FIELD(arg1, f32 *, 0xCC) = 0.0f;
                return 1;
            }
            return 0;
        }
        goto block_5;
    }
block_5:
    var_v0 = 0;
    if (temp_t5 != NULL) {
        var_v0 = M2C_FIELD(temp_t5, u8 *, 4) == 1;
    }
    return var_v0;
}
