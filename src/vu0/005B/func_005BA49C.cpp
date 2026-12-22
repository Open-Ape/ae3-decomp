/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

struct Vec4 {
    u128 q;
    Vec4() {}
    Vec4(u128 bits) { q = bits; }
    Vec4(f32 x, f32 y, f32 z, f32 w)
    {
        u128 xy, zw;
        /* matching device: pack the scalar pairs before joining them into one quadword. */
        asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
        asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
        q = (u128)__builtin_mips5900_ppacw((Words)zw, (Words)xy);
    }
};

static inline Vec4 operator+(const Vec4 &a, const Vec4 &b)
{
    Vec o;
    o = __builtin_mips5900_vadd(15, (Vec)a.q, (Vec)b.q, o);
    return Vec4((u128)o);
}

struct Zone {
    u8 pad[0xC0];
    f32 radius, height;
    u8 padC8[8];
    Vec4 position;
};

extern "C" {
s32 func_0037A7AC();
void func_00379EF8(Vec4 *, u128, u8);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
void func_00379150(u128, u128, u128);
void func_005BA49C(Zone *);
}

static inline void line(const Vec4 &a, const Vec4 &b, const Vec4 &color)
{
    func_00379150(a.q, b.q, color.q);
}

void func_005BA49C(Zone *self)
{
    if (!func_0037A7AC())
        return;
    func_00379EF8(&self->position, Vec4(1.0f, 1.0f, 0.0f, 1.0f).q, 0);
    Vec4 bottom = self->position;
    Vec4 top = bottom + Vec4(0.0f, self->height, 0.0f, 1.0f);
    line(bottom, top, Vec4(0.0f, 0.0f, 1.0f, 1.0f));
    for (f32 a = 0.0f; a < 6.28318548f; a += 0.314159244f) {
        f32 x = self->radius * func_0036DBF4(a);
        f32 z = self->radius * func_0036DA14(a);
        Vec4 rim(x, 0.0f, z, 1.0f);
        line(top, top + rim, Vec4(0.0f, 0.0f, 1.0f, 1.0f));
        line(self->position, top + rim, Vec4(0.0f, 1.0f, 0.0f, 1.0f));
    }
}
