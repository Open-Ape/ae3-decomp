#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector operations. */
typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the homogeneous origin. */
register Vec unit asm("vf0");

struct Matrix { s128 x, y, z, w; };

/* Inferred from the arithmetic: a speed that runs out over the remaining time. */
struct Mover {
    s32 unknown0;
    f32 time;
    u8 gap8[8];
    s128 direction, step;
    Matrix turn;
    f32 speed;
};

extern "C" {
extern f32 D_00635488;
void func_00441F40(Matrix *);
}

/* matching device: the explicit copy keeps the working matrix and its result in separate stack slots. */
static inline Matrix identity()
{
    Matrix m;
    func_00441F40(&m);
    s128 w = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)unit));
    s128 y = m2c_ee_pcpyud(w, 0);
    s128 x = m2c_ee_prot3w(y);
    s128 z = m2c_ee_prot3w(x);
    m.w = w;
    m.x = x;
    m.y = y;
    m.z = z;
    return Matrix(m);
}

static inline s128 scale(s128 v, f32 f)
{
    Vec r = __builtin_mips5900_vmulf(15, (Vec)v, f, (Vec)v);
    return (s128)r;
}

extern "C" void func_00108014(Mover *p)
{
    if (p->time <= 0.0f) {
        p->time = 0.0f;
        p->step = 0;
        p->turn = identity();
    } else {
        f32 dt = D_00635488;
        p->step = scale(scale(p->direction, p->speed), dt);
        p->speed -= p->speed * dt / p->time;
        p->time -= dt;
    }
}
