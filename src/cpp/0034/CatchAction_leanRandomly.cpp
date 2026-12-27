#include "common.h"
#include "m2c_macros.h"

typedef int Words __attribute__((vector_size(16)));

static inline Words Pack(f32 x, f32 y)
{
    Words p;
    /* matching device: pack a pair of scalar lanes in a general register. */
    asm("ppacw %0,%1,%2" : "=r"(p) : "r"(y), "r"(x));
    return p;
}

/* The two adjacent 0x1C-byte records appear to describe interpolation tracks. */
struct Track {
    f32 t, duration;
    f32 (*curve)(f32);
    s32 fieldC;
    f32 current, start, end;
};

extern "C" f32 Random_float(void *, f32, f32);
extern "C" u8 gameRandom[];
extern "C" f32 easeBump(f32);

/* Bends the player a little to a random side, up to 15 degrees, and back within half a second. */
extern "C" void CatchAction_leanRandomly(void *self)
{
    void *owner = M2C_FIELD(self, void **, 0x20);
    /* matching device: reuse s0 for the minimum and the packed vector lanes. */
    register f32 zero asm("s0") = 0.0f;
    f32 duration = 0.5f;
    /* matching device: keep the minimum operation after loading the duration. */
    asm("" : "+f"(duration));
    f32 t = zero <? duration;

    f32 a = Random_float(gameRandom, -0.1745329f, 0.08726645f);
    M2C_FIELD(owner, Track *, 0x160).duration = duration;
    M2C_FIELD(owner, Track *, 0x160).t = t;
    M2C_FIELD(owner, Track *, 0x160).curve = easeBump;
    M2C_FIELD(owner, Track *, 0x160).end = a;
    M2C_FIELD(owner, Track *, 0x160).start = M2C_FIELD(owner, Track *, 0x160).current;

    f32 b = Random_float(gameRandom, -0.26179934f, 0.26179934f);
    M2C_FIELD(owner, Track *, 0x17C).duration = duration;
    M2C_FIELD(owner, Words *, 0x260) = __builtin_mips5900_ppacw(Pack(zero, zero), Pack(zero, 6.0f));
    M2C_FIELD(owner, Track *, 0x17C).t = t;
    M2C_FIELD(owner, Track *, 0x17C).curve = easeBump;
    M2C_FIELD(owner, Track *, 0x17C).end = b;
    M2C_FIELD(owner, Track *, 0x17C).start = M2C_FIELD(owner, Track *, 0x17C).current;
}
