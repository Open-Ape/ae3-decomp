#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector interpolation. */
typedef float Vec __attribute__((vector_size(16)));
/* Field roles inferred from the model and timer accesses. */
struct Model {
    u8 pad[0x40];
    Vec pos;
    Vec dir;
};
struct Owner { u8 pad[0x14]; Model *model; u8 pad18[0x18]; s32 mode; };

extern "C" {
extern f32 game_pictureTime;
void Puppet_setPosition(void *, s128 *);
}

static inline Vec blend(Vec start, Vec end, f32 t)
{
    Vec a = __builtin_mips5900_vmulf(15, start, 1.0f - t, start);
    Vec b = __builtin_mips5900_vmulf(15, end, t, end);
    return __builtin_mips5900_vadd(15, a, b, a);
}

struct Action {
    void *vt;
    Owner *owner;
    Vec start;
    s128 end;
    Vec dir;
    s32 mode;
    f32 duration, elapsed;
};
extern "C" {
f32 fastCos(f32);
s128 monkeyFlying_blendDirection(s128, s128, f32);
void Puppet_setDirection(s32, s128);

/* Moves a flying monkey smoothly to the chosen point and turns it slowly into the direction of flight. */
s32 monkey_FlyingMoveProcess_glide(Action *p)
{
    Owner *owner = p->owner;
    Model *model = owner->model;
    f32 time = p->elapsed + game_pictureTime;
    /* matching device: leave the elapsed value in f0 for the in-place division. */
    register f32 duration asm("$f12") = p->duration;
    p->elapsed = time;

    if (time < duration) {
        Vec start = p->start;
        s128 end = p->end;
        time /= duration;
        f32 angle = time * 3.1415927f;
        f32 t = (1.0f - fastCos(angle)) * 0.5f;
        Vec point = blend(start, (Vec)end, t);
        Puppet_setPosition(model, (s128 *)&point);
        Puppet_setDirection((s32)model, monkeyFlying_blendDirection((s128)model->dir, (s128)p->dir, 0.1f));
        return 0;
    }
    Puppet_setPosition(model, &p->end);
    owner->mode = p->mode;
    return 2;
}
}
