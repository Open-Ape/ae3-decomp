#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
typedef float Vec __attribute__((vector_size(16)));

/* Layouts inferred from the field accesses. */
struct Walker {
    u8 pad[0x20];
    u128 position;
    u8 pad30[0x2C];
    f32 height;
    u8 pad60[0x800];
    Vec home;
};
struct Game { u8 pad[0xA0]; f32 radius; };
struct Mode {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void set(s32);
};

static inline u128 setY(u128 v, f32 y)
{
    u128 lo;
    /* matching device: interleave the new Y word with the original X. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), lo);
}
static inline u128 sub(u128 a, u128 b) { return (u128)__builtin_mips5900_vsub(15, (Vec)a, (Vec)b, (Vec)a); }
static inline u128 dot3(u128 a, u128 b)
{
    Vec d;
    d = __builtin_mips5900_vmul(15, (Vec)a, (Vec)b, (Vec)a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    return (u128)d;
}
static inline f32 getX(u128 v)
{
    f32 x;
    /* matching device: extract the low word without a conversion. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}
static inline f32 length(u128 v) { return __builtin_sqrtf(getX(dot3(v, v))); }
/* matching device: single max.s and min.s instructions; with the compiler's own operators the bounds are scheduled
   one place later. */
static inline f32 maxF(f32 a, f32 b)
{
    f32 r;
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}
static inline f32 minF(f32 a, f32 b)
{
    f32 r;
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}
static inline f32 clamp(f32 low, f32 high, f32 v) { return minF(maxF(v, low), high); }

extern "C" {
extern Game *D_00697CF4;
void func_00345570(Walker *, f32);
void func_003451C0(Walker *, f32);
/* matching device: the returned address is declared as the mode object. */
Mode *func_0032161C();

/* Slows the walker down near the edge of its area and turns it round. */
void func_0033449C(Walker *self)
{
    f32 distance = length(setY(sub(setY(self->position, self->height), (u128)self->home), 0.0f));
    f32 radius = D_00697CF4->radius;
    if (radius * 0.75f < distance)
        func_00345570(self, clamp(0.3f, 1.0f, (radius - distance) / (radius * 0.25f) * 2.0f));
    func_003451C0(self, 4.188789368f);
    func_0032161C()->set(0);
}
}
