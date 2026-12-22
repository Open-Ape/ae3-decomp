/* matching device: -mvu0-use-vf1-vf31 enables the matrix rows on VU0. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: read the constant VU0 vector (0, 0, 0, 1). */
register v4sf vz asm("vf0");

struct Matrix {
    u128 x, y, z, w;
    Matrix() {}
    Matrix(const Matrix &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};

/* Inferred from the flag test and the placement vectors. */
struct Actor {
#ifdef VERSION_SCPS_15096
    u8 pad[0x100];
#else
    u8 pad[0x110];
#endif
    u128 facing, scale;
    u8 gap130[0x10];
    u128 offsets[4];
#ifdef VERSION_SCPS_15096
    u8 gap170[0x60];
#else
    u8 gap180[0x80];
#endif
    u128 shake;
    u8 gap210[0x354];
    bool plain;
    u8 gap565[0x17AB];
    u128 sway;
};

extern "C" {
/* matching device: returns the matrix by value; the definition spells out the result pointer and a v4sf argument. */
Matrix func_0010647C(u128);
/* matching device: the definition takes a void *. */
void func_00441F40(Matrix *);
/* matching device: the definition takes v4sf pointers and returns the first one, which is unused here. */
void func_00441F70(Matrix *, const Matrix *, const Matrix *);
/* matching device: the definition returns s128. */
u128 func_0044BD3C(f32, f32, f32, f32);
}

static inline u128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    u128 xy, zw;
    /* matching device: pack the scalar lanes in general registers. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw((v4si)zw, (v4si)xy);
}

static inline s32 Equal(u128 a, u128 b)
{
    v4si bits = __builtin_mips5900_pceqw((v4si)a, (v4si)b);
    s32 result;
    /* matching device: reduce the four lane masks to a single result. */
    asm("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(result) : "r"(bits));
    return result;
}

static inline u128 Add(u128 a, u128 b) { return (u128)__builtin_mips5900_vadd(15, (v4sf)a, (v4sf)b, (v4sf)a); }

static inline Matrix Translate(u128 t)
{
    Matrix m;
    func_00441F40(&m);
    v4sf w;
    w = __builtin_mips5900_vmove(7, (v4sf)t, w);
    w = __builtin_mips5900_vmove(8, vz, w);
    v2di zero = (v2di)(__int128_t)0;
    v2di last = __builtin_mips5900_pcpyud(zero, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    u128 y = (u128)__builtin_mips5900_pcpyud(last, zero);
    u128 x = (u128)__builtin_mips5900_prot3w((v4si)y);
    u128 z = (u128)__builtin_mips5900_prot3w((v4si)x);
    m.x = x;
    m.y = y;
    m.z = z;
    m.w = (u128)w;
    return Matrix(m);
}

static inline Matrix Scale(f32 s)
{
    Matrix m;
    func_00441F40(&m);
    v4sf v = (v4sf)func_0044BD3C(s, s, s, 0.0f);
    m.x = (u128)__builtin_mips5900_vsub(14, v, v, v);
    m.y = (u128)__builtin_mips5900_vsub(13, v, v, v);
    m.z = (u128)__builtin_mips5900_vsub(11, v, v, v);
    m.w = (u128)vz;
    return Matrix(m);
}

static inline Matrix Scale(u128 s)
{
    Matrix m;
    func_00441F40(&m);
    v4sf v = (v4sf)s;
    m.x = (u128)__builtin_mips5900_vsub(14, v, v, v);
    m.y = (u128)__builtin_mips5900_vsub(13, v, v, v);
    m.z = (u128)__builtin_mips5900_vsub(11, v, v, v);
    m.w = (u128)vz;
    return Matrix(m);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    func_00441F40(&r);
    func_00441F70(&r, &a, &b);
    return r;
}

/* Placement of the actor model: a plain scale when the flag is set, otherwise position, facing and both scales. */
extern "C" Matrix func_00444E58(Actor *p)
{
    if (p->plain)
        return Translate(Pack(0.0f, 0.0f, 0.0f, 0.0f)) * Scale(2.5f);
    if (Equal(p->facing, Pack(0.0f, 0.0f, 0.0f, 0.0f)))
        p->facing = Pack(0.0f, 0.0f, 1.0f, 0.0f);
    u128 position = Add(Add(Add(Add(Add(p->offsets[0], p->offsets[1]), p->offsets[2]), p->offsets[3]), p->sway), p->shake);
    return Translate(position) * func_0010647C(p->facing) * Scale(1.8f) * Scale(p->scale);
}
