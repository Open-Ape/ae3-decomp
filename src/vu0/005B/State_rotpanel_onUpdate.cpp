/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
struct Matrix {
    s128 x, y, z, w;
};

struct Owner {
    u8 pad0[0x88];
    bool ready;
    u8 pad89[0x5D0 - 0x89];
    Matrix pose;
};

struct State_rotpanel {
    u8 pad0[0x14];
    Owner *owner;
    u8 pad18[0x40 - 0x18];
    s32 state;
    f32 angle;
};

extern "C" {
f32 fastSin(f32);
f32 fastCos(f32);
s128 simd_withW(s128, f32);
void Matrix_construct(Matrix *);
Matrix *Matrix_fromQuaternion(Matrix *, s128);
void State_rotpanel_onUpdate(State_rotpanel *self);
}

static inline Matrix rotation(s128 q)
{
    Matrix m;
    Matrix_construct(&m);
    return *Matrix_fromQuaternion(&m, q);
}

static inline s128 axisAngle(s128 axis, f32 angle)
{
    f32 half = angle;
    f32 s = fastSin(half);
    Vec v = __builtin_mips5900_vmulf(15, (Vec)axis, s, (Vec)axis);
    return simd_withW((s128)v, fastCos(half));
}

void State_rotpanel_onUpdate(State_rotpanel *self)
{
    switch (self->state) {
    case 1:
        self->angle += 0.369599104f;
        break;
    case 2:
        self->angle = 0.0f;
        if (self->owner->ready == 1)
            self->state = 1;
        break;
    }
    self->angle = 0.0f;
    Owner *owner = self->owner;
    owner->pose = rotation(axisAngle(m2c_ee_vec4_bits(0.0f, 1.0f, 0.0f, 0.0f), self->angle));
}
