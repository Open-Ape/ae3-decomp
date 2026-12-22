#include "m2c_ee_packed.h"

/* matching device: disable global common subexpression elimination across the state switch. */
typedef float Vec __attribute__((vector_size(16)));
/* matching device: the VU0 constant vector (0, 0, 0, 1). */
register Vec unit asm("vf0");

struct Obj {
    Vec size;
    u8 pad10[0x10];
    s32 length;
    u8 pad24[0x10];
    s32 frame;
    s32 state;
    f32 width;
    u8 pad40[4];
    f32 scale;
};

static inline Vec pair(f32 x, f32 y)
{
    return (Vec)m2c_ee_ppacw(m2c_ee_ppacw_bits(0.0f, 0.0f), m2c_ee_ppacw_bits(y, x));
}

/* Squeeze effect: the width shrinks to one, then to zero, and odd lengths swap the two axes. */
extern "C" void func_001ECA64(Obj **self)
{
    Obj *obj = *self;
    switch (obj->state) {
    case 0:
        obj->width = 25.0f;
        obj->scale = 1.0f;
        obj->state = 1;
        /* fall through */
    case 1: {
        bool done = false;
        if (obj->frame < 171) {
            obj->width += (1.0f - obj->width) * (1.0f / 3.0f);
        } else {
            obj->width += (0.02f - obj->width) * 0.318309873f /* 1 / pi */;
            if (obj->width < 0.1f)
                done = true;
        }
        s32 odd = obj->length & 1;
        if ((u8)odd)
            obj->size = pair(obj->width, 1.0f / obj->width);
        else
            obj->size = pair(1.0f / obj->width, obj->width);
        Vec v = pair(obj->scale, obj->scale);
        obj->size = __builtin_mips5900_vmul(15, obj->size, v, v);
        if (obj->frame == obj->length + 50)
            obj->scale = 5.0f;
        obj->scale += (1.0f - obj->scale) * (2.0f / 5.0f);
        if (done)
            obj->size = unit;
        break;
    }
    }
}
