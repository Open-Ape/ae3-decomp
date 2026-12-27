/* matching device: -mvu0-use-vf1-vf31 for the vector math. */
#include "game/entity/RoundCameraEntity.h"

typedef float v4sf __attribute__((vector_size(16)));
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

static inline Vec4 operator+(Vec4 a, const Vec4 &b)
{
    v4sf o;
    o = __builtin_mips5900_vadd(15, (v4sf)a.q, (v4sf)b.q, o);
    return Vec4((u128)o);
}

struct DbgDraw;
extern "C" void DbgDraw_construct(DbgDraw *) throw();

/* The debug-draw context: a function-local static built by DbgDraw_construct on first use (guard D_0072C6C8). */
struct DbgDraw {
    u8 data[0x10];
    DbgDraw() { DbgDraw_construct(this); }
};

inline DbgDraw &GetD_0072C6E0()
{
    static DbgDraw s;
    return s;
}

extern "C" {
s32 isDebugDisplayOn() throw();
void EntityTransform_drawBox(Vec4 *, u128, u8) throw();
f32 fastSin(f32) throw();
f32 fastCos(f32) throw();
void DbgDraw_addLine(DbgDraw *, u128, u128, u128, u128) throw();
}

static inline Vec4 rim(f32 angle, f32 r)
{
    f32 x = r * fastCos(angle);
    f32 z = r * fastSin(angle);
    return Vec4(x, 0.0f, z, 1.0f);
}

static inline void line(DbgDraw &d, const Vec4 &a, const Vec4 &ca, const Vec4 &b, const Vec4 &cb)
{
    DbgDraw_addLine(&d, a.q, ca.q, b.q, cb.q);
}

/* Debug view: the cylinder's wall as forty panels with a cross each, and the spokes of both ends. */
extern "C" void RoundCameraEntity_draw(RoundCameraEntity *self)
{
    if (!isDebugDisplayOn())
        return;
    EntityTransform_drawBox((Vec4 *)&self->settings.transform.position, Vec4(1.0f, 0.0f, 0.0f, 1.0f).q, 0);
    for (s32 i = 0; i < 40; i++) {
        f32 r = self->settings.touchRadius;
        f32 a = i * 0.15707962f;
        f32 b = (i + 1.0f) * 0.15707962f;
        Vec4 p = (Vec4 &)self->settings.transform.position + rim(a, r);
        Vec4 q = (Vec4 &)self->settings.transform.position + rim(b, r);
        DbgDraw &d = GetD_0072C6E0();
        Vec4 blue(0.0f, 0.0f, 1.0f, 1.0f), red(1.0f, 0.0f, 0.0f, 1.0f);
        line(d, p, red, q, blue);
        Vec4 up(0.0f, self->settings.height, 0.0f, 1.0f);
        line(d, p + up, red, q + up, blue);
        line(d, p, red, q + up, blue);
        line(d, q, red, p + up, blue);
        Vec4 pink(1.0f, 0.0f, 1.0f, 1.0f);
        line(d, p, pink, (Vec4 &)self->settings.transform.position, pink);
        line(d, p + up, pink, (Vec4 &)self->settings.transform.position, pink);
        line(d, p + up, pink, (Vec4 &)self->settings.transform.position + up, pink);
    }
}
