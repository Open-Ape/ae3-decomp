/* matching device: -mvu0-use-vf1-vf31 for the scale matrices. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the homogeneous row (0, 0, 0, 1). */
register Vec unit asm("vf0");

struct Matrix {
    u128 row[4];
    Matrix();
};

/* The text pointer is quadword aligned, so the constructor copies two quadwords. */
struct Name {
    union {
        char text[32];
        u128 q[2];
    };

    Name(const char *s)
    {
        const u128 *p = (const u128 *)s;
        q[0] = p[0];
        q[1] = p[1];
    }
};

/* Inferred from the effect updates. */
struct Effect { char id[4]; };
struct Emitter {
    u128 position;
    s32 state;
    f32 scale;
    f32 size;
    f32 delay;
    u8 pad20[4];
    Effect ring;
    Effect core;
};

extern "C" {
u128 func_0044BD3C(f32, f32, f32, f32);
s32 func_0018BEDC(Effect *, const Name &, const Matrix &, s32);
void func_0036252C(const Name &, u128, s32, s32, s32, s32, s32, f32);
extern const char D_006CF120[], D_006CF140[], D_006CF160[];
}

/* Zero scale: all four lanes take k. */
static inline Matrix Scale(f32 k)
{
    Matrix m;
    /* matching device: hold t6 and t7 here so that the name is stored ahead of the matrix rows. */
    asm("" : "=m"(m) : : "t6", "t7");
    Vec v = (Vec)func_0044BD3C(k, k, k, k);
    u128 x = (u128)__builtin_mips5900_vsub(14, v, v, v);
    u128 w = (u128)unit;
    u128 y = (u128)__builtin_mips5900_vsub(13, v, v, v);
    u128 z = (u128)__builtin_mips5900_vsub(11, v, v, v);
    m.row[0] = x;
    m.row[1] = y;
    m.row[2] = z;
    m.row[3] = w;
    return Matrix(m);
}

/* Starts both warp effects at zero scale and plays the warp-in sound. */
extern "C" void func_0017DBA4(Emitter *self, f32 delay)
{
    switch (self->state) {
    case 0:
        self->delay = delay;
        self->size = 1.0f;
        {
            Matrix hidden = Scale(0.0f);
            Name name(D_006CF120);
            func_0018BEDC(&self->ring, name, hidden, 1);
        }
        {
            Matrix hidden = Scale(0.0f);
            Name name(D_006CF140);
            func_0018BEDC(&self->core, name, hidden, 1);
        }
        self->state = 1;
        {
            Name name(D_006CF160);
            func_0036252C(name, self->position, 64, 64, 0, 0, 0, 1.0f);
        }
        break;
    case 1:
        break;
    case 2:
        self->delay = delay;
        break;
    }
}
