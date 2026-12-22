#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));

/* Layout inferred from the fields used here. */
struct Obj {
    Vec size;
    Vec offset;
    s32 length;
    u8 pad24[0x10];
    s32 frame;
    s32 state;
    f32 width;
    f32 speed;
    f32 drop;
};
extern "C" u8 D_00698E48[];
extern "C" f32 func_0036F548(void *random, f32 low, f32 high);

/* matching device: storing through a plain vector reference keeps the store after the next constant load. */
static inline void set(Vec &v, Vec a) { v = a; }

/* X and Y with Z and W set to zero. */
static inline Vec pair(f32 x, f32 y)
{
    return (Vec)m2c_ee_ppacw(m2c_ee_ppacw_bits(0.0f, 0.0f), m2c_ee_ppacw_bits(y, x));
}

/* Starts, then updates, the squash and stretch and the drop of a falling line. */
extern "C" void func_001EC654(Obj **self)
{
    Obj *obj = *self;
    switch (obj->state) {
    case 0: {
        obj->drop = -2.0f - (f32)obj->length * 2.0f;
        f32 x = func_0036F548(D_00698E48, 0.7f, 0.9f);
        f32 y = func_0036F548(D_00698E48, 0.5f, 0.8f);
        /* matching device: reload the object after the two calls. */
        Obj *next = *self;
        obj->size = pair(x, y);
        next->state = 1;
        next->width = 0.5f;
        set(next->offset, pair(0.0f, -next->drop));
        next->width = func_0036F548(D_00698E48, 0.6f, 0.9f);
    }
        /* fall through */
    case 1: {
        Obj *cur = *self;
        cur->speed += (1.0f - cur->width) * 0.09f;
        cur->width += cur->speed;
        cur->speed *= 0.68f;
        if (cur->width == 0.0f)
            cur->width = 0.01f;
        cur->size = pair(cur->width, 1.0f / cur->width);
        cur->drop += -cur->drop / ((f32)(cur->length + 1) * 0.05f + 2.0f);
        cur->offset = pair(0.0f, -cur->drop);
        break;
    }
    }
}
