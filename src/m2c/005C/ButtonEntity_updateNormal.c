#include "common.h"
#include "m2c_macros.h"
#include "game/entity/ButtonEntity.h"

void Animator_setMotionByName();
void shortShake_getOffset(void *, f32, f32);
void ButtonEntity_updateProhibitTime(void *);
void ButtonEntity_changeState(void *);
extern const f32 game_pictureTime;

/* matching device: use the EE floating-point maximum instruction. */
static inline f32 maxFloat(f32 a, f32 b)
{
    f32 result;
    __asm__("max.s %0,%1,%2" : "=f"(result) : "f"(a), "f"(b));
    return result;
}

/* One step of a normal button: waits for a hit, changes the state and starts the animation for on or off, then shakes
 * and pauses. */
void ButtonEntity_updateNormal(ButtonEntity *self)
{
    s32 state = self->f2BC;
    s32 source = M2C_FIELD(self->model, s32 *, 0xFC);

    switch (state) {
    case 2:
        ButtonEntity_updateProhibitTime(self);
        break;

    case 3:
        if (self->hit != 0) {
            ButtonEntity_changeState(self);
            self->f2C0 = M2C_FIELD(self, f32 *, 0x124);
            self->animationTime = -0.1f;
            void *pos = &self->animationOn;
            if (M2C_FIELD(self, u8 *, 0x254))
                pos = &self->animationOff;
            Animator_setMotionByName(source, pos);
            self->f3B8 = 0.0f;
            self->f3B4 = 0.0f;
            self->f2BC = 4;
            f32 time = self->f3B8;
            shortShake_getOffset(&self->local.position, time, time);
        }
        break;

    case 4:
        self->f2C0 = maxFloat(self->f2C0 - game_pictureTime, 0.0f);
        self->f3B8 += game_pictureTime;
        shortShake_getOffset(&self->local.position, self->f3B4, 0.0f);
        if (self->f3B8 > 1.0f) {
            self->f2BC = 2;
        }
        break;
    }
}
