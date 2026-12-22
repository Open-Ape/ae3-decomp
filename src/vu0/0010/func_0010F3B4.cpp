/* matching device: -mvu0-use-vf1-vf31 enables VU0 vector arithmetic. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: the VU0 constant register (0, 0, 0, 1). */
register v4sf vz asm("vf0");

struct Vec4 {
    u128 q;
};

struct Matrix {
    Matrix();
    Vec4 r[4];
};

struct Rows {
    v4si x, y, z;
    u128 w;
    Rows() {}
    /* matching device: the last row is read first. */
    Rows(const Rows &m) { w = m.w; x = m.x; y = m.y; z = m.z; }
};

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

struct Object {
    u8 pad0[0x40];
    u128 position;
    u128 direction;
    u8 pad60[0x20];
    u128 scale;
    u8 pad90[0xF0];
    Matrix transform;
    u8 pad1C0[0xC];
    s32 mode;
};

extern "C" {
void func_00441F40(void *);
v4sf *func_00441F70(void *, const void *, const void *);
/* matching device: the matrix is returned by value; the definition takes the result address as its first argument. */
Matrix func_004526F8(v4si, v4si, v4si, u128);
}

static inline Rows Translate(u128 offset)
{
    Rows m;
    func_00441F40(&m);
    /* matching device: w is filled lane by lane, between the steps that build the unit rows. */
    v4sf w;
    v2di zero = (v2di)(__int128_t)0;
    v4si unitW = (v4si)vz;
    w = __builtin_mips5900_vmove(7, (v4sf)offset, w);
    v4si turned = __builtin_mips5900_prot3w(unitW);
    w = __builtin_mips5900_vmove(8, vz, w);
    v2di high = __builtin_mips5900_pcpyud(zero, (v2di)turned);
    v2di y = __builtin_mips5900_pcpyud(high, zero);
    m.y = (v4si)y;
    v4si x = __builtin_mips5900_prot3w((v4si)y);
    m.w = (u128)w;
    m.x = x;
    v4si z = __builtin_mips5900_prot3w(x);
    m.z = z;
    return Rows(m);
}

static inline ScaleMatrix Scale(u128 value)
{
    ScaleMatrix m;
    func_00441F40(&m);
    v4sf v = (v4sf)value;
    m.r[0] = __builtin_mips5900_vsub(14, v, v, v);
    m.r[1] = __builtin_mips5900_vsub(13, v, v, v);
    m.r[2] = __builtin_mips5900_vsub(11, v, v, v);
    ScaleMatrix result = m;
    m.r[3] = vz;
    return result;
}

static inline Matrix operator*(const Rows &a, const Matrix &b)
{
    Matrix r;
    func_00441F70(&r, &a, &b);
    return r;
}

static inline Matrix operator*(const Matrix &a, const ScaleMatrix &b)
{
    Matrix r;
    func_00441F70(&r, &a, &b);
    return r;
}

static inline u128 SetY(u128 v, f32 y)
{
    v4si low;
    /* matching device: replace Y while preserving the other three lanes. */
    __asm__("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(v));
    return (u128)__builtin_mips5900_pcpyld(__builtin_mips5900_pcpyud((v2di)v, (v2di)v), (v2di)low);
}

static inline v4si SetW(v4si v, f32 w)
{
    v4si high;
    /* matching device: form the upper pair from Z and the low word of W. */
    __asm__("ppacw %0,%1,%2" : "=r"(high) : "r"(w), "r"(v));
    high = __builtin_mips5900_prot3w(high);
    return (v4si)__builtin_mips5900_pcpyld((v2di)high, (v2di)v);
}

/* Returns the object's transform: identity, built from position, direction and scale, or the stored matrix. */
extern "C" Matrix func_0010F3B4(const Object *self)
{
    switch (self->mode) {
    case 0:
        return self->transform;
    case 1: {
        /* matching device: both the packed and the float view of each vector stay in use. */
        u128 direction = self->direction;
        v4sf forward = (v4sf)direction;
        u128 upward = SetY(0, 1.0f);
        v4sf up = (v4sf)upward;
        v4sf side = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(up, forward), forward, up);
        v4si sideRow = SetW((v4si)side, 0.0f);
        v4si forwardRow = SetW((v4si)direction, 0.0f);
        Matrix basis = func_004526F8(sideRow, (v4si)upward, forwardRow, (u128)vz);
        return Translate(self->position) * basis * Scale(self->scale);
    }
    default:
        return Matrix();
    }
}
