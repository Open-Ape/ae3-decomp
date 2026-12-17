#include "common.h"
#include "m2c_ee_packed.h"
/* matching device: disable global common subexpression elimination across the state switch. */
typedef float Vec __attribute__((vector_size(16)));

typedef struct {
    Vec size;
    u8 pad[0x10];
    s32 length;
    u8 pad24[0x10];
    s32 frame;
    s32 state;
    u8 pad3c[8];
    f32 scale;
} Obj;

static inline Vec pair(f32 x, f32 y)
{
    return (Vec)m2c_ee_ppacw(m2c_ee_ppacw_bits(0.0f, 0.0f), m2c_ee_ppacw_bits(y, x));
}

void func_001EC974(Obj **self)
{
    Obj *obj = *self;
    switch (obj->state) {
    case 0:
        obj->scale = 3.5f;
        obj->size = pair(3.5f, 1.0f);

        obj->state = 1;
        /* fall through */
    case 1:
        obj->size = pair(obj->scale, 1.0f / obj->scale);
        if (obj->frame == obj->length / 3 + 5) {
            Vec v = pair(5.0f, 1.0f);
            obj->size = __builtin_mips5900_vmul(15, v, obj->size, v);
        }
        obj->scale += (1.0f - obj->scale) * (1.0f / 3.0f);
        break;
    }
}
