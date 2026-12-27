#include "common.h"
#include "m2c_macros.h"
#include "game/entity/ButtonEntity.h"

void shortShake_getOffset(void *, f32, f32);
void Timer_subtract(void *, f32);
void Timer_advance(void *, f32);
f32 Timer_clamp(f32 *, f32, f32);
void ButtonEntity_updateProhibitTime();
void ButtonEntity_updateToggleBar();
void ButtonEntity_changeState();
extern const f32 game_pictureTime;

/* matching device: max.s */
static inline f32 EE_fmaxx(f32 a, f32 b) { f32 r; __asm__("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b)); return r; }
/* One step of a toggle switch with a bar: waits for a hit, changes the state, then shakes and pauses, while the times
 * of both animations run. */
void ButtonEntity_updateToguru(ButtonEntity *self) {
    f32 temp_f12;
    s32 temp_t6;

    temp_t6 = self->f2BC;
    switch (temp_t6) {                              /* irregular */
    case 2:
        self->f46C = 1U;
        ButtonEntity_updateProhibitTime(self);
        break;
    case 4:
        self->f46C = 1U;
        self->f2C0 = EE_fmaxx((f32) (self->f2C0 - game_pictureTime), 0.0f);
        self->f3B8 = (f32) (self->f3B8 + game_pictureTime);
        shortShake_getOffset(&self->local.position, self->f3B4, 0.0f);
        if (self->f3B8 > 1.0f) {
            self->f2BC = 2;
        }
        break;
    case 3:
        self->f46C = 0U;
        if (self->hit != 0) {
            ButtonEntity_changeState(self);
            self->f3B8 = 0.0f;
            self->f46C = 1U;
            temp_f12 = self->f3B8;
            self->f2BC = 4;
            self->f2C0 = (f32) M2C_FIELD(self, f32 *, 0x124);
            *(s32 *)&self->f3B4 = 0;
            shortShake_getOffset(&self->local.position, temp_f12, temp_f12);
        }
        break;
    }
    if (self->f46C != 0) {
        Timer_advance(&self->switchTime, 1.0f);
    } else {
        Timer_subtract(&self->switchTime, game_pictureTime);
    }
    Timer_clamp(&self->switchTime, 0.0f, 0.5666666f);
    M2C_FIELD(self, u8 *, 0x254) = (u8) M2C_FIELD(self, u8 *, 0x264);
    ButtonEntity_updateToggleBar(self);
}
