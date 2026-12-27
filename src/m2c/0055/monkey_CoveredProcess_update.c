#include "common.h"
#include "m2c_macros.h"
void monkeyBody_flashDamage(s32 *);
void MonkeyEntity_create(s32, s128, s128, s32, s32, s32, s32);
s32 monkeyTask_update(void *, s32, u8, u8);
/* Inferred from the two quadwords passed to sound_playAt. */
typedef struct { s128 a, b; } Name;
s32 sound_playAt(const Name *, s128, s32, s32, u8, s32, u8, f32);
void monkey_CoveredProcess_breakCover(void *, s128);
extern const Name D_00704E90;

/* Runs the monkey in its cover each frame, shows and sounds hits, and when its stamina is gone breaks the cover and
 * creates the monkey named in the profile. */
s32 monkey_CoveredProcess_update(void *arg0, s32 arg1) {
    Name key;
    u8 var_a3;
    s32 var_v0;
    void *temp_s1;
    void *temp_s2;

    temp_s1 = M2C_FIELD(arg0, void **, 4);
    temp_s2 = M2C_FIELD(temp_s1, void **, 0x14);
    if (M2C_FIELD(arg0, u8 *, 0x40) != 0) {
        monkeyBody_flashDamage(temp_s1);
        s128 pos = M2C_FIELD(temp_s2, s128 *, 0x40);
        key = D_00704E90;
        f32 scale = 1.0f;
        sound_playAt(&key, pos, 64, 64, 0, 0, 0, scale);
        M2C_FIELD(arg0, _Bool *, 0x40) = 0U;
    }
    var_a3 = 1;
    if (!(M2C_FIELD(temp_s1, f32 *, 0x44) <= 0.0f)) {
        var_a3 = 0;
    }
    if (monkeyTask_update(arg0 + 0x38, arg1, 0, var_a3) != 0) {
        monkey_CoveredProcess_breakCover(arg0, M2C_FIELD(temp_s2, s128 *, 0x40));
        s128 localArg2 = M2C_FIELD(temp_s2, s128 *, 0x50);
        s128 localArg1 = M2C_FIELD(temp_s2, s128 *, 0x40);
        s32 localArg0 = M2C_FIELD(temp_s1, s32 *, 8) + 0x20;
        MonkeyEntity_create(localArg0, localArg1, localArg2, 0, 0, 0, 0);
        var_v0 = 2;
    } else {
        var_v0 = 0;
    }
    return var_v0;
}
