/* matching device: enable VU0 vector builtins with -mvu0-use-vf1-vf31. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

struct Matrix {
    v4si x, y, z;
    v4sf w;
    Matrix() {}
    Matrix(const Matrix &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};

extern "C" void func_00441F40(Matrix *);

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
Matrix *func_0047DAE4(Matrix *, v4sf);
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

extern "C" Matrix *boss_Missile_006A5180_getWorldMatrix(Matrix *out, Object *p)
{
    Matrix first, temp, rotation;
    f32 unit = 1.0f;
    s128 pos = p->position;
    func_00441F40(&temp);
    first = *func_0047DAE4(&temp, (v4sf)pos);
    s128 axis = Pack(0.0f, unit, 0.0f);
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
    temp = *func_00359E74(&rotation, (v4sf)q);
    func_00441F40(out);
    func_00441F70(out, &first, &temp);
    return out;
}
