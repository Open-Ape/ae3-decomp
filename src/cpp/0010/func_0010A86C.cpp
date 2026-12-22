#include "common.h"

struct Palette { s32 id; void *data; };

struct ClutBlender {
    s32 unk0;
    Palette palettes[2];
    s32 current;
    s32 slot;
};

/* Fades a texture through a list of palettes. The layout follows the constructor func_0010A7FC. */
struct PaletteFade {
    void *texture;
    ClutBlender blender;
    u8 pad20[4];
    f32 position, period, time;
    void **palettes;
    s32 count;
    bool active;
    s32 mode;
};

extern "C" {
extern f32 D_00635488;
f64 sin(f64);
/* matching device: the first argument is a pointer; the definition declares it s32. */
void func_0023FD3C(ClutBlender *, void *, void *, f32);
void func_0023FEB8(ClutBlender *);
/* matching device: the result is read as s32 and the last argument is a pointer; the definition uses u8 and s32. */
s32 func_0026B0CC(void *, s32, void *);
}

/* matching device: one-instruction clamps, so that the count is read first. */
static inline f32 larger(f32 a, f32 b)
{
    f32 r;
    /* matching device: see above. */
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

static inline f32 smaller(f32 a, f32 b)
{
    f32 r;
    /* matching device: see above. */
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

static inline f32 clamp(f32 v, f32 low, f32 high)
{
    return smaller(larger(v, low), high);
}

/* Moves the fade along (mode 1 follows a sine wave), blends the two nearest palettes and applies the result. */
extern "C" void func_0010A86C(PaletteFade *self)
{
    if (!self->active)
        return;
    switch (self->mode) {
    case 0:
        break;
    case 1:
        self->time += D_00635488;
        if (self->period == 0.0f)
            self->period = 1.0f;
        self->position = (sin(self->time * 3.1415927f / self->period) + 1.0) * 0.5;
        break;
    }
    f32 position = clamp(self->position, 0.0f, 1.0f) * (self->count - 1);
    s32 index = (s32)position;
    if (index == self->count - 1)
        index = self->count - 2;
    ClutBlender *blender = &self->blender;
    func_0023FD3C(blender, self->palettes[index], self->palettes[index + 1], position - index);
    func_0023FEB8(blender);
    Palette *palette = self->blender.palettes;
    palette += blender->current;
    func_0026B0CC(self->texture, self->blender.slot, palette->data);
}
