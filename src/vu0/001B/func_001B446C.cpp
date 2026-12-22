/* matching device: -mvu0-use-vf1-vf31 for the vector arithmetic. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));
/* matching device: vf0 supplies the constant lanes. */
register Vec unit asm("vf0");

struct Name { s128 lo, hi; };
struct Matrix {
    s128 x, y, z, pos;
};

struct Model;
/* Layout inferred from the pose lookups. */
struct Actor {
    u8 pad0[0x28];
    Model *model;
    u8 pad2C[0x6CC - 0x2C];
    s32 side;
    u8 pad6D0[0xC];
    bool active;
    u8 pad6DD[0x730 - 0x6DD];
    Matrix saved;
};

extern "C" {
extern const s128 D_006D5620, D_006D56B0, D_006D56C0;
extern const Name D_006D5630, D_006D5650, D_006D5670, D_006D5690, D_00735240;
void func_00441F40(Matrix *);
Matrix func_0027641C(Model *, const Name &);
Matrix func_00277E6C(Model *, const Name *);
}

static inline bool same(s128 a, s128 b)
{
    s32 r;
    /* matching device: compare the four words and test the inverted mask. */
    asm("pceqw %0,%1,%2\n\tppach %0,$0,%0\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(r) : "r"(a), "r"(b));
    return r;
}

static inline s128 rotateLanes(s128 a) { return (s128)__builtin_mips5900_prot3w((Words)a); }
static inline s128 upperHalves(s128 a, s128 b) { return (s128)__builtin_mips5900_pcpyud((Pair)a, (Pair)b); }

static inline Matrix Identity()
{
    Matrix m;
    func_00441F40(&m);
    s128 zero = 0;
    m.pos = upperHalves(zero, rotateLanes((s128)unit));
    m.y = upperHalves(m.pos, zero);
    m.x = rotateLanes(m.y);
    m.z = rotateLanes(m.x);
    return Matrix(m);
}

static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec scale(Vec v, f32 k) { return __builtin_mips5900_vmulf(15, v, k, v); }

static inline s128 position(const Matrix &m)
{
    /* matching device: read the position one instruction after the call returns. */
    asm("" : "+m"((s128 &)m.pos));
    return m.pos;
}

static inline s128 middle(s128 a, s128 b)
{
    Vec v = scale(add((Vec)a, (Vec)b), 0.5f);
    return (s128)v;
}

/* Writes the pose that belongs to the given key; returns whether there is one. */
extern "C" s32 func_001B446C(Actor *self, void *, s128 key, Matrix *out)
{
    if (!self->active)
        return 0;
    if (same(key, D_006D5620)) {
        *out = Identity();
        if (self->side == 1) {
            /* matching device: the names are filled inside the calls, after the first position is read. */
            Name first, second;
            out->pos = middle(position(func_0027641C(self->model, (first = D_006D5630, first))),
                              func_0027641C(self->model, (second = D_006D5650, second)).pos);
        } else {
            Name first, second;
            out->pos = middle(position(func_0027641C(self->model, (first = D_006D5670, first))),
                              func_0027641C(self->model, (second = D_006D5690, second)).pos);
        }
        return 1;
    }
    if (same(key, D_006D56B0)) {
        *out = func_00277E6C(self->model, &D_00735240);
        return 1;
    }
    if (same(key, D_006D56C0)) {
        *out = self->saved;
        return 1;
    }
    return 0;
}
