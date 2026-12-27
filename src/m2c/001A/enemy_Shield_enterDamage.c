#include "common.h"
#include "m2c_macros.h"
#include "game/enemies/enemy_Shield.h"

void enemy_Flash_begin(void *, f32);
M2C_UNK shield_Machine_dispatch(s32, M2C_UNK);
M2C_UNK enemy_ActionMachine_dispatch(void *, M2C_UNK);
M2C_UNK Puppet_applyMotions(s32);
s32 Puppet_setMotion(s32, void *, s32, s32, f32);
f32 Puppet_getMotionLength(s32, M2C_UNK, M2C_UNK);
extern M2C_UNK enemy_Shield_DamageFlashContinuation_vtable;
extern s8 D_007340F0;
extern M2C_UNK *D_007340F8;

/* Reduces shield durability, requesting destruction at zero or starting a half-second flash and trying to play the hit
 * motion otherwise. */
s32 enemy_Shield_enterDamage(enemy_Shield *self, s32 arg1) {
    f32 temp_f0;
    s32 temp_s0;

    if (D_007340F0 == 0) {
        D_007340F0 = 1;
        D_007340F8 = &enemy_Shield_DamageFlashContinuation_vtable;
    }
    temp_f0 = self->unknown_3C0 - self->unknown_2E0;
    self->unknown_3C0 = temp_f0;
    if (temp_f0 <= 0.0f) {
        self->unknown_3C0 = 0.0f;
        shield_Machine_dispatch(arg1, 2);
    } else {
        *(M2C_UNK ***)&self->stateB_value = &D_007340F8;
        enemy_Flash_begin(&self->partB, 0.5f);
        enemy_ActionMachine_dispatch(&self->linkB, 3);
        temp_s0 = (s32)self->base_second;
        if (Puppet_setMotion(temp_s0, self->base_third + 0x20, 0, 0, 0.0f) != 0) {
            Puppet_applyMotions(temp_s0);
        }
        Puppet_getMotionLength(temp_s0, 0, 0);
    }
    return 0;
}
