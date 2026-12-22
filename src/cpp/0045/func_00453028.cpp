// Follows the target's x and z: x sets the phase of two timed tracks, z sets the third component of both sampled
// positions; the second track runs 0.01 behind on the phase, which wraps at 1.
#include "common.h"

struct Vec4;

/* matching device: the index is a plain member; a const one is stored too late. */
struct ElemRef {
    Vec4 *const p;
    s32 i;
    ElemRef(Vec4 *p_, s32 i_) : p(p_), i(i_) {}
    void operator=(f32 f) const;
    operator f32() const;
};

struct Vec4 {
    u128 q;
    ElemRef operator[](s32 i) { return ElemRef(this, i); }
};

inline ElemRef::operator f32() const
{
    u128 t;
    /* matching device: keep the three delay nops before mtsab and extract the selected word with qfsrv. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(p->q));
    f32 f;
    /* matching device: read the low word as a scalar. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

/* matching device: single-instruction min.s and max.s; the built-in operators schedule the x constants first. */
static inline f32 minf(f32 a, f32 b)
{
    f32 r;
    __asm__("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}
static inline f32 maxf(f32 a, f32 b)
{
    f32 r;
    __asm__("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

struct Track {
    u8 pad[0xA4];
    f32 time;
    s32 offset;
    u8 padAC[4];
};
struct Object {
    u8 pad[0x30];
    Vec4 a, b;
    u8 pad50[0x50];
    Track first, second;
    f32 phase;
};
struct Target {
    u8 pad[0x30];
    Vec4 position;
};

extern "C" {
Target *func_00221644();
u128 func_0036F83C(Track *);
u128 func_0044BD80(u128, s32, f32);
void func_00453028(Object *self);
}

inline void ElemRef::operator=(f32 f) const
{
    p->q = func_0044BD80(p->q, i, f);
}

void func_00453028(Object *self)
{
    Vec4 position = func_00221644()->position;
    f32 x = position[0] + 120.0f;
    x *= 1.0f / 240.0f;
    f32 near = maxf(minf(x, 1.0f), 0.0f);
    f32 z = position[2] + 90.0f;
    self->first.offset = 0;
    z *= 1.0f / 180.0f;
    self->phase = 1.0f - near;
    self->first.time = self->phase;
    Vec4 a;
    a.q = func_0036F83C(&self->first);
    a[2] = -60.0f + z * 120.0f;
    self->a = a;
    self->second.time = self->phase;
    self->second.offset = 0;
    Vec4 b;
    b.q = func_0036F83C(&self->second);
    b[2] = -60.0f + z * 120.0f;
    self->b = b;
    self->phase += 0.01f;
    if (self->phase >= 1.0f)
        self->phase = 0.0f;
}
