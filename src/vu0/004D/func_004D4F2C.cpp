/* Moves a thrown pickup one frame: bounces it off walls and floors, lets it come
 * to rest, or applies gravity while it is in the air. */
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
register Vec unit asm("vf0");

struct Pickup {
    u8 pad00[0xA0];
    s128 position, velocity, up;
    f32 phase, spin, base;
    u8 hit, tested;
    u8 padDE[0x129 - 0xDE];
    u8 attached;
};
struct Hit {
    s128 point, normal;
    s32 pad20[3];
    u8 found;
};

extern "C" {
extern f32 D_00635488;
extern u8 D_00698E48[];
void func_0029023C(Hit *, s128, s128, s32, s32, s32);
f32 func_0036F548(void *, f32, f32);
s32 func_00207508(s128);
void func_004D4F2C(Pickup *self);
}

static inline s128 add(s128 a, s128 b) { return (s128)__builtin_mips5900_vadd(15, (Vec)a, (Vec)b, (Vec)a); }
static inline s128 sub(s128 a, s128 b) { return (s128)__builtin_mips5900_vsub(15, (Vec)a, (Vec)b, (Vec)a); }
static inline s128 mul(s128 a, s128 b) { return (s128)__builtin_mips5900_vmul(15, (Vec)a, (Vec)b, (Vec)a); }
static inline s128 scaled(s128 v, f32 s)
{
    return (s128)__builtin_mips5900_vmulf(15, (Vec)v, s, (Vec)v);
}
/* Leaves x + y + z in the first lane. */
static inline Vec sum3(Vec d)
{
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return __builtin_mips5900_vaddbc(15, d, d, 4, d);
}
static inline f32 low(s128 v)
{
    f32 f;
    /* matching device: take the low word without converting its float bits. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}
static inline f32 yOf(s128 v) { return low(m2c_ee_prot3w(v)); }
static inline f32 dot(s128 a, s128 b)
{
    Vec d = __builtin_mips5900_vmul(15, (Vec)a, (Vec)b, (Vec)a);
    d = sum3(d);
    return low((s128)d);
}
static inline s128 normalized(s128 v)
{
    Vec d = sum3((Vec)mul(v, v));
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    return (s128)__builtin_mips5900_vmulf(15, (Vec)v, inv, (Vec)v);
}
static inline s128 withY(s128 v, f32 y)
{
    s128 lo;
    /* matching device: put y into the second word. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), lo);
}
static inline s128 yAxis()
{
    /* matching device: v starts unset; both VU0 instructions together write every lane. */
    Vec v;
    v = __builtin_mips5900_vsub(13, unit, unit, v);
    v = __builtin_mips5900_vaddbc(2, unit, unit, 8, v);
    return (s128)v;
}
static inline f32 maximum(f32 a, f32 b)
{
    f32 r;
    /* matching device: max.s */
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}
static inline s128 vec4(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy, zw;
    /* matching device: single ppacw instructions take the float bits. */
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return m2c_ee_ppacw(zw, xy);
}
static inline f32 absolute(f32 x)
{
    f32 r;
    /* matching device: abs.s */
    asm("abs.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}
/* Turns the up axis back towards the y axis. */
static inline void straighten(Pickup *self, f32 keep, f32 rest)
{
    self->up = normalized(add(scaled(self->up, keep), scaled(yAxis(), rest)));
}

void func_004D4F2C(Pickup *self)
{
    f32 dt = D_00635488;
    Hit hit;
    func_0029023C(&hit, add(sub(self->position, self->velocity), vec4(0.0f, self->base, 0.0f, 0.0f)),
                  add(self->position, self->velocity), 0, 0, 0);
    if (hit.found) {
        self->position = hit.point;
        if (yOf(hit.normal) < 0.5f) {
            self->velocity = mul(self->velocity, vec4(-0.4f, 0.3f, -0.4f, 0.0f));
            self->spin *= func_0036F548(D_00698E48, -2.0f, 2.0f);
        } else if (yOf(self->velocity) > -0.4f) {
            self->velocity = 0;
            self->attached = 0;
            self->up = normalized(add(scaled(yAxis(), 0.25f), scaled(self->up, 0.75f)));
            while (absolute(self->spin) > 2.5f)
                self->spin *= 0.5f;
        } else {
            s128 velocity = self->velocity;
            self->velocity = add(velocity, scaled(hit.normal, dot(hit.normal, velocity) * -2.0f));
            f32 damping = func_0036F548(D_00698E48, 0.3f, 0.5f);
            self->velocity = scaled(self->velocity, damping);
            self->spin *= 0.92f;
            straighten(self, 0.25f, 0.75f);
        }
    } else {
        self->velocity = withY(self->velocity, maximum(yOf(self->velocity) - dt * 6.0f, dt * -180.0f));
        self->spin *= 0.95f;
        self->position = add(self->position, self->velocity);
        if (func_00207508(self->position)) {
            self->spin *= 0.92f;
            straighten(self, 0.25f, 0.75f);
            self->attached = 0;
        }
    }
}
