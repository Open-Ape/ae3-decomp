/* Drops a pickup that runs out: mode 1 throws it in the given direction, any other mode scatters
 * it upwards around that direction. */
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));

struct Name { s128 lo, hi; };

/* Layout inferred from the update and drawing functions. */
struct Pickup {
    u8 pad00[0x28];
    s32 source;
    u8 pad2C[0xB0 - 0x2C];
    Vec velocity, up;
    f32 phase, rate;
    u8 padD8[0x129 - 0xD8];
    u8 attached, moved, timed;
    u8 pad12C[0x154 - 0x12C];
    f32 timer, remaining;
};

extern "C" {
extern u8 D_00698E48[]; /* random number state */
s128 func_00359D08(); /* random unit vector */
s32 func_0036F508(void *, s32, s32);
f32 func_0036F548(void *, f32, f32);
void func_004D2AEC(Pickup *, const Name *, s128, s32);
void func_004D31F8(Pickup *self, s32 mode, s128 position, s128 direction, s32 kind, s32 source, f32 timer);
}

static inline f32 getY(s128 v)
{
    s128 rotated = m2c_ee_prot3w(v);
    f32 y;
    /* matching device: take the low word of a packed vector. */
    asm("sll %0,%1,0" : "=r"(y) : "r"(rotated));
    return y;
}

static inline f32 absolute(f32 v)
{
    f32 r;
    /* matching device: abs.s as an asm, which shortens the scheduler's path to the product. */
    asm("abs.s %0,%1" : "=f"(r) : "f"(v));
    return r;
}

static inline s128 scaled(s128 v, f32 s)
{
    return (s128)__builtin_mips5900_vmulf(15, (Vec)v, s, (Vec)v);
}

/* The vector without its y part. */
static inline s128 horizontal(s128 v)
{
    s128 xy;
    /* matching device: replace the Y lane while keeping X, Z and W. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(0.0f), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), xy);
}

void func_004D31F8(Pickup *self, s32 mode, s128 position, s128 direction, s32 kind, s32 source, f32 timer)
{
    Name name;
    name.lo = 0;
    name.hi = 0;
    func_004D2AEC(self, &name, position, kind);
    self->remaining = 7.0f;
    self->moved = 0;
    self->timed = 1;
    self->source = source;
    self->attached = 1;
    self->timer = timer;

    switch (mode) {
    case 1:
        self->velocity = (Vec)direction;
        break;
    case 0:
    default: {
        s128 random = func_00359D08();
        f32 half = 0.5f;
        /* The bounds are set here so that their loads come before the load of 1.5. */
        f32 low = 0.3f, high = 0.7f;
        s128 spread = scaled(random, half);
        *(s128 *)&self->velocity = random;
        f32 y = absolute(getY(random));
        /* matching device: keep the random vector in use until the product is ready, so the
         * scaled vector gets its own register. */
        asm("" : "+r"(random) : "r"(spread));
        y *= 1.5f;
        asm("" : "+f"(y) : "r"(random));
        /* matching device: add.s as an asm; the C addition moves the load of 0.5 behind prot3w. */
        asm("add.s %0,%0,%1" : "+f"(y) : "f"(half));
        s128 xy;
        /* matching device: insert the Y lane; the extra operand keeps this before the upper copy. */
        asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(spread), "j"(half));
        *(s128 *)&self->velocity = m2c_ee_pcpyld(m2c_ee_pcpyud(spread, spread), xy);
        s128 push = horizontal(direction);
        /* matching device: finish the horizontal vector before the call. */
        asm("" : "+r"(push) : "m"(self->velocity));
        Vec offset = (Vec)scaled(push, func_0036F548(D_00698E48, low, high));
        Vec velocity = self->velocity;
        self->velocity = __builtin_mips5900_vadd(15, velocity, offset, velocity);
        break;
    }
    }
    self->up = (Vec)func_00359D08();
    self->phase = func_0036F548(D_00698E48, 0.0f, 1.0f);
    self->rate = func_0036F548(D_00698E48, 5.0f, 15.0f);
    if (!func_0036F508(D_00698E48, 0, 2))
        self->rate = -self->rate;
}
