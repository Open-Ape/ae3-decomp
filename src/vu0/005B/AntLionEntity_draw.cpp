/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
#include "game/entity/AntLionEntity.h"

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

extern "C" {
s32 isDebugDisplayOn();
void EntityTransform_drawBox(Vec4 *, u128, u8);
f32 fastSin(f32);
f32 fastCos(f32);
void drawDebugLine(u128, u128, u128);
void AntLionEntity_draw(AntLionEntity *);
}

static inline void line(const Vec4 &a, const Vec4 &b, const Vec4 &color)
{
    drawDebugLine(a.q, b.q, color.q);
}

void AntLionEntity_draw(AntLionEntity *self)
{
    if (!isDebugDisplayOn())
        return;
    EntityTransform_drawBox((Vec4 *)&self->center, Vec4(1.0f, 1.0f, 0.0f, 1.0f).q, 0);
    Vec4 bottom = self->center.quad;
    Vec4 top = bottom + Vec4(0.0f, self->height, 0.0f, 1.0f);
    line(bottom, top, Vec4(0.0f, 0.0f, 1.0f, 1.0f));
    for (f32 a = 0.0f; a < 6.28318548f; a += 0.314159244f) {
        f32 x = self->radius * fastCos(a);
        f32 z = self->radius * fastSin(a);
        Vec4 rim(x, 0.0f, z, 1.0f);
        line(top, top + rim, Vec4(0.0f, 0.0f, 1.0f, 1.0f));
        line(self->center.quad, top + rim, Vec4(0.0f, 1.0f, 0.0f, 1.0f));
    }
}
