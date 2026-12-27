#include "common.h"

typedef struct Obj2C8 {
    u8 pad0[0x23C];
    f32 timer;
    u8 pad240[0x48];
    s32 state;
} Obj2C8;

extern u32 D_00649714;
void MGSMetalBody_shakeRandomly(Obj2C8 *self, s32 mask, f32 t);
void MGSMetalBody_cameraBehindPlayer(Obj2C8 *self);

/* Updates, then picks the next state from the pressed buttons. */
void MGSMetalBody_stateChooseByButton(Obj2C8 *self)
{
    u32 pad;

    MGSMetalBody_shakeRandomly(self, 0x03030303, 0.3f);
    MGSMetalBody_cameraBehindPlayer(self);
    pad = D_00649714;
    if (pad & 4) {
        self->timer = 0.0f;
        self->state = 0x1A;
    } else if (pad & 8) {
        self->timer = 0.0f;
        self->state = 0x1D;
    } else if (pad & 0x20) {
        self->timer = 0.0f;
        self->state = 0x14;
    } else if (pad & 0x10) {
        self->timer = 0.0f;
        self->state = 0x17;
    }
}
