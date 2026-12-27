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

static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy;
    u128 zw;
    /* matching device: pack the first pair of float lanes */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: pack the second pair of float lanes */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)(__builtin_mips5900_ppacw((v4si)zw, xy));
}

struct Transform {
    f32 pos[4], rot[4], scale[4];
};
struct Source {
    void (**vt)(Source *, Transform *, int);
};
struct Object {
    u8 pad[0x154];
    Source **source;
};

/* Gives the matrix that the path has at a time, for barrels that turn as their path says; returns 0 without a path. */
extern "C" int BarrelEntity_getPathMatrix(Object *self, Matrix *out, f32 time)
{
    if (self->source) {
        Transform raw;
        Source *source = *self->source;
        source->vt[7](source, &raw, 0x111);
        u128 pos = MakeVec4(raw.pos[0], raw.pos[1], raw.pos[2], raw.pos[3]);
        u128 rot = MakeVec4(raw.rot[0], raw.rot[1], raw.rot[2], raw.rot[3]);
        Matrix result = Translate(pos) * QuatMatrix(rot);
        *out = result;
        return 1;
    } else {
        return 0;
    }
}
