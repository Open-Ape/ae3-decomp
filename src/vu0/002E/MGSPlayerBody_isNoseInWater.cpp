/* Tests whether the nose of an actor is inside the box it can climb: the point is moved into the space of the box and
 * compared with half its size. */
#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: use VU0 arithmetic. */
typedef float Vec __attribute__((vector_size(16)));

/* The 32-byte name, passed by value through a temporary. */
struct Name {
    s128 lo, hi;
    Name(const Name &other) { *this = other; }
};

struct Matrix {
    Vec x, y, z;
    union {
        Vec pos;
        s128 posBits;
    };
};

/* Layout inferred from the loads. */
struct Body {
    u8 pad[0x290];
    s128 boxPos, boxSize, boxRotation;
};

extern "C" {
extern const Name D_00700160; /* mark_nose */
void Matrix_construct(Matrix *); /* identity */
Matrix *Matrix_fromQuaternion(Matrix *, s128); /* rotation */
void Matrix_invert(Matrix *, const Matrix *); /* inverse */
s32 Puppet_getMarkMatrixByName(Body *, const Name &, Matrix *); /* matrix of a named part */
s32 MGSPlayerBody_isNoseInWater(Body *);
}

static inline f32 getX(s128 v)
{
    f32 x;
    /* matching device: move the low word to a scalar. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}
static inline f32 getY(s128 v) { return getX(m2c_ee_prot3w(v)); }
static inline f32 getZ(s128 v) { return getX(m2c_ee_pcpyud(v, 0)); }

static inline Vec transform(const Matrix *m, Vec v)
{
    Vec t = __builtin_mips5900_vmulbc(15, m->x, v, 1, v);
    t = __builtin_mips5900_vmaddbc(15, t, m->y, v, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, m->z, v, 4, t);
    return __builtin_mips5900_vmaddbc(15, t, m->pos, v, 8, t);
}

s32 MGSPlayerBody_isNoseInWater(Body *self)
{
    Matrix m, local;
    Matrix_construct(&m);
    Matrix_construct(&local);
    Matrix_fromQuaternion(&m, self->boxRotation);
    m.posBits = self->boxPos;
    Matrix_invert(&local, &m);

    Puppet_getMarkMatrixByName(self, Name(D_00700160), &m);
    Vec nose = transform(&local, m.pos);

    s128 size = self->boxSize;
    f32 sizeX = getX(size), sizeY = getY(size), sizeZ = getZ(size);
    f32 halfX = sizeX * 0.5f, halfY = sizeY * 0.5f, halfZ = sizeZ * 0.5f;
    s128 p = (s128)nose;
    f32 x = getX(p), y = getY(p), z = getZ(p);
    if (-halfX < x && x < halfX && -halfY < y && y < halfY && -halfZ < z && z < halfZ)
        return 1;
    return 0;
}
