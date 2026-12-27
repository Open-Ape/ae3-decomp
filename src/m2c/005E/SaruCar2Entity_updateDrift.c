#include "common.h"
#include "m2c_macros.h"
#include "game/entity/SaruCar2Entity.h"

typedef struct { s128 a, b; } Name;
s32 sound_playAt(const Name *, s128, s32, s32, u8, s32, u8, f32);
f32 saruCar_angleDifference(f32, f32);
f32 SaruCar2Entity_getPathTurn(void *, f32);
extern f32 game_pictureTime;
extern const Name D_00719D30;

static inline float magnitude(float value)
{
    float result;
    /* matching device: preserve the EE absolute-value operation. */
    __asm__("abs.s %0,%1" : "=f"(result) : "f"(value));
    return result;
}

/* Lets a fast car swing out sideways in curves, with smoke at the rear wheels and brake sounds, and straightens it
 * again afterwards. */
void SaruCar2Entity_updateDrift(SaruCar2Entity *self)
{
    Name name;
    f32 offset;
    f32 step;
    s32 state;
    s32 index;
    void *entry;

    if (self->active != 0) {
        state = self->f2E4;
        switch (state) {
        case 0:
            step = (self->f2EC +
                       (saruCar_angleDifference(self->yaw, 0.0f) * 0.021f)) * 0.96f;
            self->f2EC = step;
            self->yaw = (f32) (self->yaw + step);
            if ((magnitude(SaruCar2Entity_getPathTurn(self, self->pathTime)) > 0.01f) &&
                (self->speed > 6.0f)) {
                self->fB60 = 0.0f;
                self->f2E4 = 1;
            }
            break;
        case 1:
            self->fB60 = (f32) (self->fB60 + game_pictureTime);
            offset = SaruCar2Entity_getPathTurn(self, self->pathTime);
            self->yaw = (f32) (self->yaw +
                       (saruCar_angleDifference(self->yaw, offset * -5.0f) * 0.02f));
            if (self->fB60 > 0.67f) {
                index = 2;
                do {
                    entry = (u8 *)self + (index * 0x210);
                    index += 1;
                    M2C_FIELD(entry, s32 *, 0x318) = 0;
                } while (index < 4);
                if (!(self->updates & 0xF)) {
                    name = D_00719D30;
                    sound_playAt(&name, self->position, 0x40, 0x40, 0, 0, 0, 1.0f);
                }
            }
            if (magnitude(offset) < 0.002f) {
                self->f2E4 = 0;
            } else if (self->speed < 2.0f) {
                self->f2E4 = 0;
            }
            break;
        }
    }
}
