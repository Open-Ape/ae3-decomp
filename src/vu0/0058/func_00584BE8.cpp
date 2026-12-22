/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
/* matching device: vf0 supplies the unit numerator. */
register Vec unit asm("vf0");

namespace {

/* Layouts are inferred from the calls and the field accesses. */
struct Trace { s128 point; u8 pad[0x1C]; u8 hit; };
struct Name { s128 key[2]; };
struct Handle { u8 id[4]; } __attribute__((aligned(16)));
struct Effect { s32 life, delay; s128 *position; };
struct Owner { u8 pad[0x20]; s128 position; u8 pad30[0x2C]; f32 height; };
struct Info { u8 pad[0xB8]; s32 nextStance; };
enum { OFFSET_NEXT_STANCE = 0xB8 };
struct Action { u8 pad[0x20]; Owner *owner; u8 pad24[0x14]; Info *info; };

static inline f32 getX(Vec v)
{
    f32 x;
    /* matching device: extract the low word without a conversion. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline f32 getY(Vec v) { return getX((Vec)__builtin_mips5900_prot3w((Words)v)); }

static inline s128 setY(s128 v, f32 y)
{
    s128 low;
    /* matching device: put the scalar next to the X lane. */
    asm("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), low);
}

static inline s128 normalize(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inverse = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    return (s128)__builtin_mips5900_vmulf(15, v, inverse, v);
}

#ifdef VERSION_SCPS_15096
/* The Japanese version draws its random numbers inline. */
static inline f32 randomBetween(f32 low, f32 high)
{
    Vec v;
    /* matching device: draw the next number (1 to 2) from the VU0 random register, in statement order. */
    asm volatile("vrnext.x %0,R" : "=j"(v));
    v = __builtin_mips5900_vsubbc(1, v, unit, 8, v);
    f32 x;
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x * (high - low) + low;
}
#endif

static inline s128 pack(f32 x, f32 y, f32 z, f32 w)
{
    s128 zw = m2c_ee_ppacw_bits(w, z);
    s128 xy = m2c_ee_ppacw_bits(y, x);
    return m2c_ee_ppacw(zw, xy);
}

}

extern "C" {
extern void *D_00698E48;
extern const char D_0070A4D0[], D_0070A4E0[];
void func_0029023C(Trace *, s128, s128, s32, s32, s32);
void *func_00221680(void);
void *func_00221644(void);
void func_00238F04(void *, const char *, s128, s128, void *);
f32 func_0036F548(void *, f32, f32);
void func_0035AB88(Name *, const char *);
void func_00165494(Handle *, Name *, s128, s128, s128);
Effect *func_0016533C(Handle *);
}

/* Fires a shot: chooses the stance from the aim's height, clips the shot at the first obstacle and
 * starts the muzzle flash. */
extern "C" void func_00584BE8(Action *self, s128 *target, s128 aim)
{
    s128 point = *target;
#ifndef VERSION_SCPS_15096
    s128 start;
    /* matching device: empty; keeps the unclipped point in its own register. */
    asm("" : "=r"(start) : "0"(point));
#endif
    s128 direction = normalize((Vec)aim);
    s32 stance = 2;
    /* matching device: step one pointer to the field, and name it, so that both use one register. */
    s32 *nextStance = (s32 *)self->info;
    nextStance += OFFSET_NEXT_STANCE / sizeof(s32);
    asm("" : : "r"(nextStance));
    f32 y = getY((Vec)direction);
    if (y <= 0.3f) {
        if (!(y < -0.3f))
            stance = 0;
    } else {
        stance = 1;
    }
    *nextStance = stance;

#ifndef VERSION_SCPS_15096
    Owner *owner = self->owner;
    s128 base = setY(owner->position, owner->height);
    base = setY(base, getY((Vec)start));
    Trace trace;
    func_0029023C(&trace, base, start, 0, 0, 0);
    Vec from = (Vec)base;
    f32 half = 0.5f;
    s128 scale;
    /* matching device: empty; views the bits of the factor as a quadword for vmulx. */
    asm("" : "=r"(scale) : "0"(half));
    Vec middle = __builtin_mips5900_vmulbc(15, from, (Vec)scale, 1, from);
    if (trace.hit) {
        Vec hit = (Vec)trace.point;
        /* matching device: the scaled hit is a quadword, which orders the vector registers. */
        s128 scaled = (s128)__builtin_mips5900_vmulbc(15, hit, (Vec)scale, 1, hit);
        middle = __builtin_mips5900_vadd(15, (Vec)scaled, middle, middle);
        point = (s128)middle;
    }
#endif

    void *shots = func_00221680();
    func_00238F04(shots, D_0070A4D0, point, direction, func_00221644());
#ifdef VERSION_SCPS_15096
    f32 size = randomBetween(0.8f, 1.2f);
#else
    f32 size = func_0036F548(&D_00698E48, 0.8f, 1.2f);
#endif
    /* matching device: one-element arrays and pointers keep both addresses in saved registers. */
    Handle handles[1];
    Name names[1];
    Name *name = names;
    Handle *handle = handles;
    func_0035AB88(name, D_0070A4E0);
    func_00165494(handle, name, point, pack(size, size, size, 0.0f), direction);
    Effect *effect = func_0016533C(handle);
    effect->delay = 0;
    effect->life = 99;
    func_0016533C(handle)->position = target;
}
