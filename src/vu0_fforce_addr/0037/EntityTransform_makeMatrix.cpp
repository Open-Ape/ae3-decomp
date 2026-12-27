/* matching device: -fforce-addr to reproduce register allocation and scheduling */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: VU constant register */
register v4sf vz asm("vf0");

struct Vec4 {
    u128 q;
};

struct Matrix {
    Vec4 r[4];
};

struct Rows {
    v2di x, y, z;
    v4sf w;
    Rows() {}
    Rows(const Rows &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
    Rows &operator=(const Rows &m) { x = m.x; y = m.y; z = m.z; w = m.w; return *this; }
};

extern "C" {
void Matrix_construct(Rows *);
v4sf *Matrix_multiply(void *, const void *, const void *);
Matrix *Matrix_fromQuaternion(Rows *, u128);
}

static inline Rows Translate(u128 t)
{
    Rows m;
    Matrix_construct(&m);
    v4sf w;
    w = __builtin_mips5900_vmove(7, (v4sf)t, w);
    w = __builtin_mips5900_vmove(8, vz, w);
    v2di z = (v2di)(__int128_t)0;
    v2di r3 = __builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    v2di r1 = __builtin_mips5900_pcpyud(r3, z);
    v4si r0 = __builtin_mips5900_prot3w((v4si)r1);
    v4si r2 = __builtin_mips5900_prot3w(r0);
    m.w = (v4sf)w;
    m.x = (v2di)r0;
    m.y = (v2di)r1;
    m.z = (v2di)r2;
    return Rows(m);
}

static inline Matrix operator*(const Rows &a, const Matrix &b)
{
    Matrix r;
    Matrix_construct((Rows *)&r);
    Matrix_multiply(&r, &a, &b);
    return r;
}

static inline Matrix QuatMatrix(u128 q)
{
    Rows m;
    Matrix_construct(&m);
    return Matrix(*Matrix_fromQuaternion(&m, q));
}

struct ScaleMatrix {
    v4sf r[4];
    ScaleMatrix() {}
    ScaleMatrix(const ScaleMatrix &m)
    {
        r[0] = m.r[0];
        r[1] = m.r[1];
        r[2] = m.r[2];
        r[3] = vz;
    }
};
static inline ScaleMatrix Scale(u128 value)
{
    ScaleMatrix m;
    Matrix_construct((Rows *)&m);
    v4sf v = (v4sf)value;
    m.r[0] = __builtin_mips5900_vsub(14, v, v, v);
    m.r[1] = __builtin_mips5900_vsub(13, v, v, v);
    m.r[2] = __builtin_mips5900_vsub(11, v, v, v);
    ScaleMatrix result = m;
    result.r[3] = vz;
    m.r[3] = vz;
    return result;
}

static inline Matrix operator*(const Matrix &a, const ScaleMatrix &b)
{
    Matrix r;
    Matrix_construct((Rows *)&r);
    Matrix_multiply(&r, &a, &b);
    return r;
}

struct Object {
    u128 pos, rotation;
    u128 scale;
    Matrix transform;
};

/* Makes the matrix from position, rotation and scale, stores it in the transform and returns it; called after each
 * change of these values. */
extern "C" Matrix *EntityTransform_makeMatrix(Object *self)
{
    Matrix *out = &self->transform;
    Matrix result = Translate(self->pos) * QuatMatrix(self->rotation) * Scale(self->scale);
    out->r[0] = result.r[0];
    out->r[1] = result.r[1];
    out->r[2] = result.r[2];
    out->r[3] = result.r[3];
    return out;
}
