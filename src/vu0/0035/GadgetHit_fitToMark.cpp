/*
 * Fits two spheres to the named joint of a model. The transformed X axis gives the common radius; the centers lie on
 * the Y axis, moved in from both ends by that radius.
 */
/* matching device: -mvu0-use-vf1-vf31 enables the matrix and length operations. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

struct Matrix { Vec x, y, z, w; };
struct Name { u128 lo, hi; Name(const char *); };
/* Inferred from the model link and the two position and radius outputs. */
struct Sphere { Vec center; f32 radius; };
struct Link { u8 pad[4]; void **model; };
struct Owner { u8 pad[0x2E4]; Link *link; };
struct Self {
    u8 pad[0x24];
    Sphere *left, *right;
    Owner *owner;
    u8 gap[0xC];
    const char *name;
};

extern "C" {
void Matrix_construct(Matrix *);
void *Model_getMarks(void *);
/* matching device: the arguments are typed as addresses; the definition takes words. */
s32 LocatorSet_getMatrixByName(void *, const Name &, Matrix *);
}

/* matching device: the pair is packed as u128 and returned as s128, which keeps retail's copy of the shared pair. */
static inline s128 pair(f32 hi, f32 lo)
{
    u128 r;
    asm("ppacw %0,%1,%2" : "=r"(r) : "r"(hi), "r"(lo));
    return (s128)r;
}

static inline Vec pack(f32 x, f32 y, f32 z, f32 w)
{
    s128 zw = pair(w, z);
    s128 xy = pair(y, x);
    return (Vec)__builtin_mips5900_ppacw((Words)zw, (Words)xy);
}

/* The rows are read before the products, so they stay in registers across the radius stores. */
static inline Vec transform(const Matrix &m, Vec p)
{
    Vec x = m.x;
    Vec y = m.y;
    Vec z = m.z;
    Vec w = m.w;
    Vec t = __builtin_mips5900_vmulbc(15, x, p, 1, p);
    t = __builtin_mips5900_vmaddbc(15, t, y, p, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, z, p, 4, t);
    return __builtin_mips5900_vmaddbc(15, t, w, p, 8, t);
}

static inline f32 length(Vec p)
{
    Vec d = __builtin_mips5900_vmul(15, p, p, p);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 x;
    /* matching device: extract the low word of the dot product. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(d));
    return __builtin_sqrtf(x);
}

extern "C" void GadgetHit_fitToMark(Self *self)
{
    void *link = *self->owner->link->model;
    Matrix m;
    Matrix_construct(&m);
    void *model = Model_getMarks(link);
    LocatorSet_getMatrixByName(model, Name(self->name), &m);
    f32 x = length(transform(m, pack(1, 0, 0, 0)));
    f32 y = length(transform(m, pack(0, 1, 0, 0)));
    if (x > 0 && y > 0) {
        f32 offset = (y - x) / y;
        Sphere *left = self->left;
        Sphere *right = self->right;
        Vec negative = pack(0, -offset, 0, 1);
        left->center = transform(m, negative);
        left->radius = x;
        Vec positive = pack(0, offset, 0, 1);
        right->radius = x;
        right->center = transform(m, positive);
    }
}
