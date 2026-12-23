#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float Vec __attribute__((vector_size(16)));
/* matching device: -mvu0-use-vf1-vf31 makes the unit vector available in vf0. */
register Vec unit asm("vf0");

struct Matrix {
    u128 x, y, z, w;
};
extern "C" void func_00441F40(Matrix *);

static inline Matrix Identity()
{
    Matrix m;
    func_00441F40(&m);
    v2di zero = (v2di)(s128)0;
    v2di w = __builtin_mips5900_pcpyud(zero, (v2di)__builtin_mips5900_prot3w((v4si)unit));
    v2di y = __builtin_mips5900_pcpyud(w, zero);
    v4si x = __builtin_mips5900_prot3w((v4si)y);
    v4si z = __builtin_mips5900_prot3w(x);
    m.y = (u128)y;
    m.x = (u128)x;
    m.w = (u128)w;
    m.z = (u128)z;
    return Matrix(m);
}

/* The two matrix fields are inferred from the composition and the return copy. */
struct State {
    void *model;
    u8 pad[12];
    Matrix result, base;
    u8 gap[0x24];
    f32 time;
};
extern "C" {
void Timer_advance(f32 *, f32);
Matrix *func_00359F44(Matrix *, const void *);
void EntityStateMachine_update(void *);
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);

static inline Matrix Build(const void *p)
{
    Matrix m;
    func_00441F40(&m);
    return *func_00359F44(&m, p);
}

static inline Matrix Product(const Matrix &a, const Matrix &b)
{
    Matrix m;
    func_00441F40(&m);
    func_00441F70(&m, &a, &b);
    return m;
}

Matrix func_0037F978(State **self, const void *p)
{
    Timer_advance(&(*self)->time, 1.0f);
    Matrix local = Build(p);
    EntityStateMachine_update((*self)->model);
    State *s = *self;
    if (s->time > 0.2f)
        s->result = Product(s->base, local);
    else
        s->result = Identity();
    return (*self)->base;
}
}
