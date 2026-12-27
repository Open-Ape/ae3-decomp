/* matching device: -fno-optimize-sibling-calls -fno-guess-branch-probability preserves the instruction order. */
#include "common.h"
#include "m2c_macros.h"

void EffectHandle_stop();
void *EffectHandle_following(u16 *);
void CameraRequest_destruct_base();
void PlayerEffects_playSmallSplash();
void PlayerEffects_playSoundAtBody();
void PlayerEffects_stopLoop();
void PlayerState_deleteInner();
void Mover_reset();
extern M2C_UNK PlayerState_vtable;
extern M2C_UNK PlayerSwimming_vtable;
extern M2C_UNK PlayerSwimmingCamera_vtable;
extern M2C_UNK D_0070F988;
extern M2C_UNK D_0070FAB8;

/* Ends the swimming state: all water effects and the motor sound stop, a splash and its sound mark the way out of the
 * water. */
void PlayerSwimming_destruct(void *arg0) {
    void *temp_s0_2;
    s32 var_s4;
    void *temp_s0;
    void *temp_s3;
    void *var_s2;

    temp_s0 = arg0 + 0xC0;
    var_s2 = arg0 + 0xC4;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &PlayerSwimming_vtable;
    var_s4 = 1;
    temp_s3 = M2C_FIELD(arg0, void **, 0x20);
    Mover_reset(temp_s3 + 0x10);
    PlayerEffects_playSmallSplash(M2C_FIELD(arg0, void **, 0x20) + 0x3D0);
    *(s32 *)EffectHandle_following((u16 *)temp_s0) = 0;
    EffectHandle_stop(temp_s0, 1);
    EffectHandle_stop(arg0 + 0xBC, 1);
    do {
        EffectHandle_stop(var_s2, 1);
        var_s4 -= 1;
        var_s2 += 4;
    } while (var_s4 >= 0);
    temp_s0_2 = temp_s3 + 0x3D0;
    PlayerEffects_stopLoop(temp_s0_2, 0);
    M2C_FIELD(temp_s3, _Bool *, 0x851) = 0;
    PlayerEffects_playSoundAtBody(temp_s0_2, &D_0070FAB8);
    PlayerEffects_playSoundAtBody(temp_s0_2, &D_0070F988);
    M2C_FIELD(arg0, M2C_UNK **, 0xF0) = &PlayerSwimmingCamera_vtable;
    CameraRequest_destruct_base(arg0 + 0xF0);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &PlayerState_vtable;
    PlayerState_deleteInner(arg0);
}
