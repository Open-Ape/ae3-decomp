/* matching device: enable VU0 vector builtins with -mvu0-use-vf1-vf31. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: read the VU0 constant register. */
register v4sf vz asm("vf0");

struct Matrix {
    v4si x, y, z;
    v4sf w;
    Matrix() {}
    Matrix(const Matrix &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
    Matrix &operator=(const Matrix &m) {
        x = m.x; y = m.y; z = m.z; w = m.w;
        return *this;
    }
};

extern "C" void func_00441F40(Matrix *);

static inline void Translate(Matrix &out, Matrix &m, u128 t)
{
    func_00441F40(&m);
    v4sf w;
    /* matching device: the second masked move replaces the remaining lane. */
    w = __builtin_mips5900_vmove(7, (v4sf)t, w);
    w = __builtin_mips5900_vmove(8, vz, w);
    v2di z = (v2di)(__int128_t)0;
    v2di r3 = __builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    v2di r1 = __builtin_mips5900_pcpyud(r3, z);
    v4si r0 = __builtin_mips5900_prot3w((v4si)r1);
    v4si r2 = __builtin_mips5900_prot3w(r0);
    m.w = w;
    m.x = r0;
    m.y = (v4si)r1;
    m.z = r2;
    out = m;
}

static inline u128 Pack(f32 x, f32 y, f32 z)
{
    v4si xy, zw;
    /* matching device: pack the low word of each scalar. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: pack the z and zero lanes. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(0.0f), "r"(z));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

extern "C" {
Matrix *func_00359E74(Matrix *, v4sf);
v4sf *func_00441F70(Matrix *, Matrix *, Matrix *);
s128 func_0044C3C8(s128, f32);
float func_004748AC(s128, s128);
}

static inline f32 Root(f32 x, v4sf ready)
{
    f32 r;
    /* matching device: issue the delayed EE square root after the cross product. */
    __asm__("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(r) : "f"(x), "j"(ready));
    return r;
}

/* Positions and directions inferred from the translation and dot product. */
struct Object {
    u8 pad[0xF0];
    s128 position, direction;
};

extern "C" Matrix *boss_Missile_006A5320_getWorldMatrix(Matrix *out, Object *p)
{
    Matrix first, temp, rotation;
    f32 unit = 1.0f;
    s128 pos = p->position;
    Translate(first, temp, pos);
    s128 axis = Pack(0.0f, 0.0f, unit);
    s128 direction = p->direction;
    f32 dot = func_004748AC(axis, direction) + unit;
    v4sf a = (v4sf)axis, b = (v4sf)direction;
    v4sf acc = __builtin_mips5900_vopmula(a, b);
    f32 doubled = dot + dot;
    /* matching device: constrain the scalar and VU inputs together. */
    __asm__("" : "+j"(b) : "f"(doubled));
    v4sf cross = __builtin_mips5900_vopmsub(acc, b, a);
    f32 len = Root(doubled, cross);
    v4sf normal = __builtin_mips5900_vmulf(15, cross, unit / len, cross);
    s128 q = func_0044C3C8((s128)normal, len * 0.5f);
    func_00441F40(&rotation);
    /* matching device: copy the rotation as four contiguous quadwords. */
    __builtin_memcpy(&temp, func_00359E74(&rotation, (v4sf)q), sizeof(temp));
    func_00441F40(out);
    func_00441F70(out, &first, &temp);
    return out;
}
