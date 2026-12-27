#include "common.h"

f32 Random_float(void *, f32, f32);

extern u8 gameRandom[];
extern f32 D_00699828;

typedef struct {
    u8 pad[0x54];
    f32 f54, f58;
    s32 f5C;
    u8 pad60[4];
    f32 f64;
} Object;

/* Starts the interval of a sound of the surroundings again and forgets how often it has played. */
void EnvSe_restart(Object *self)
{
    f32 r;
    f32 t = self->f64;
    self->f58 = self->f54;
    r = Random_float(gameRandom, 0.0f, t);
    self->f5C = 0;
    self->f58 += r + D_00699828;
}

