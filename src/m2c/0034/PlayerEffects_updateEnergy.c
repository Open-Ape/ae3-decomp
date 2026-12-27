#include "common.h"
#include "m2c_macros.h"
void EffectHandle_remove();
void EffectHandle_setDepthShift(void *, f32);
s32 Costume_hasEnergy();
void PlayerEffects_playAtJoint(void *, void *, M2C_UNK, M2C_UNK *, f32);
int player_getCostume();
extern M2C_UNK D_00711DC0;
extern M2C_UNK D_00711DD8;
extern M2C_UNK D_00711DF0;

/* Refreshes the energy effects on the player's left hand when a costume becomes available, the costume changes or the
 * player moves suddenly. */
void PlayerEffects_updateEnergy(void *arg0) {
    M2C_UNK *var_s3;
    M2C_UNK *var_s4;
    void *var_s0;
    void *var_s1;
    void *var_s2;

    var_s0 = arg0;
    var_s1 = M2C_FIELD(arg0, void **, 0);
    var_s2 = (void *)1;
    if (M2C_FIELD(var_s1, s32 *, 0x470) & 1) {
        {
            /* matching device: stage the value before releasing s3. */
            register __typeof__(var_s3) staged asm("s3") = NULL;
            __asm__("" : "+r"(staged));
            var_s3 = staged;
        }
        var_s4 = NULL;
        if (player_getCostume() == 0) {
            if (Costume_hasEnergy(M2C_FIELD(var_s1, s32 *, 4)) != 0) {
                if (M2C_FIELD(var_s0, s32 *, 0x14) != 2) {
                    M2C_FIELD(var_s0, s32 *, 0x14) = 2;
                    var_s3 = &D_00711DC0;
                    var_s4 = &D_00711DD8;
                }
            } else if (M2C_FIELD(var_s0, s32 *, 0x14) != 1) {
                M2C_FIELD(var_s0, s32 *, 0x14) = 1;
                var_s3 = &D_00711DF0;
            }
        } else {
            M2C_FIELD(var_s0, s32 *, 0x14) = 0;
        }
        var_s1 = var_s0 + 8;
        var_s2 = var_s0 + 0xC;
        EffectHandle_remove(var_s1);
        EffectHandle_remove(var_s2);
        if (var_s3 != NULL) {
            PlayerEffects_playAtJoint(var_s0, var_s1, 6, var_s3, 1.0f);
            EffectHandle_setDepthShift(var_s1, 0.25f);
        }
        if (var_s4 != NULL) {
            PlayerEffects_playAtJoint(var_s0, var_s2, 6, var_s4, 1.0f);
            EffectHandle_setDepthShift(var_s2, 0.25f);
            M2C_FIELD(var_s0, s32 *, 0x10) = 0;
        }
    }
}
