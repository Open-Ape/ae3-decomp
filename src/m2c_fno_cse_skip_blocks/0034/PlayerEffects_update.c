#include "common.h"
#include "m2c_macros.h"
s32 PlayerBody_isInAir(void *);
u16 PlayerEffects_updateEnergyLight(void *);
void PlayerEffects_addSmoke(void *, f32);
void PlayerEffects_updateSlide(void *);
void PlayerEffects_updateVoice(void *);
void PlayerEffects_startLoopAt(void *, void *, s128, s32);
void PlayerEffects_stopLoop(s32, s32);
void PlayerEffects_setLoopVolume(void *, s32, f32);
int player_getCostume(void);
extern s32 D_00711D20;

/* matching device: -fno-cse-skip-blocks preserves the conditional constant loads. */

/* matching device: max.s */
static inline f32 EE_fmaxx(f32 a, f32 b) { f32 r; __asm__("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b)); return r; }
/* matching device: min.s */
static inline f32 EE_fminn(f32 a, f32 b) { f32 r; __asm__("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b)); return r; }
/* Updates voices, energy effects and slide dust each frame, triggering wind at 70 units above the ground or 40 for the
 * ninja. */
void PlayerEffects_update(void *self) {
    f32 increased;
    f32 decreased;
    f32 threshold;
    f32 step;
    void *owner;

    PlayerEffects_updateVoice(self);
    PlayerEffects_updateEnergyLight(self);
    s32 mode = player_getCostume();
    threshold = 40.0f;
    if (mode != 3) {
        threshold = 70.0f;
    }
    owner = M2C_FIELD(self, void **, 0);
    if (threshold <= M2C_FIELD(owner, f32 *, 0x330)) {
        if (M2C_FIELD(self, f32 *, 0x18) <= 0.0f) {
            PlayerEffects_startLoopAt(self, &D_00711D20, M2C_FIELD(owner, s128 *, 0x540), 1);
        }
        increased = EE_fminn((f32) (M2C_FIELD(self, f32 *, 0x18) + 0.05f), 1.0f);
        M2C_FIELD(self, f32 *, 0x18) = increased;
        PlayerEffects_setLoopVolume(self, 0, increased);
        PlayerEffects_addSmoke(self, 0.02f);
    } else if (M2C_FIELD(self, f32 *, 0x18) > 0.0f) {
        s32 state = PlayerBody_isInAir(owner);
        step = 0.01f;

        if (state == 0) {
            step = 0.3f;
        }
        decreased = EE_fmaxx((f32) (M2C_FIELD(self, f32 *, 0x18) - step), 0.0f);
        M2C_FIELD(self, f32 *, 0x18) = decreased;
        PlayerEffects_setLoopVolume(self, 0, decreased);
        if (M2C_FIELD(self, f32 *, 0x18) <= 0.0f) {
            PlayerEffects_stopLoop((s32)self, 1);
        }
    }
    PlayerEffects_updateSlide(self);
}
