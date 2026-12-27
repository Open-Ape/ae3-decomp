#include "common.h"

/* Changes the two turn values within their limits, fades the heading vector to zero
   and lets the rate and the lean follow the first value. Field names follow ApeThrowGame_spinThrower. */

typedef long long v2di __attribute__((vector_size(16)));

struct Vec4;

/* One word of a vector, picked by index. */
struct Lane {
    Vec4 *const vec;
    const s32 index;
    Lane(Vec4 *v, s32 i) : vec(v), index(i) {}
    operator f32() const;
    const Lane &operator=(f32 f) const;
};

struct Vec4 {
    u128 q;
    Lane operator[](s32 i) { return Lane(this, i); }
};

struct Self {
    u8 pad0[0x170C];
    f32 turn, pitch;
    u8 pad1714[0xC];
    Vec4 heading;
    f32 rate, lean;
};

extern "C" void ApeThrowGame_addSpin(Self *self, f32 turn, f32 pitch, f32 fade);

static inline s128 insertLane(s128 v, s32 i, f32 f)
{
    v2di bits, mask = (v2di)(u128)0xFFFFFFFF;
    s32 sh = 16 - i * 4;
    /* matching device: the float bits go straight into the masking operation. */
    __asm__("pand %0,%1,%2" : "=r"(bits) : "r"(f), "r"(mask));
    /* matching device: rotate the value and the mask into the lane. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %2,0\n\tqfsrv %0,%0,%0\n\tqfsrv %1,%1,%1"
            : "+r"(bits), "+r"(mask) : "r"(sh));
    mask = __builtin_mips5900_pnor(mask, (v2di)(u128)0);
    return (s128)__builtin_mips5900_por(__builtin_mips5900_pand((v2di)v, mask), bits);
}

static inline f32 extractLane(s128 v, s32 i)
{
    s128 t;
    f32 f;
    /* matching device: select the word with the EE shift register. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(v));
    /* matching device: read the low word as a scalar. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

inline Lane::operator f32() const { return extractLane((s128)vec->q, index); }

inline const Lane &Lane::operator=(f32 f) const
{
    vec->q = (u128)insertLane((s128)vec->q, index, f);
    return *this;
}

/* matching device: the one-instruction maximum and minimum. */
static inline f32 Max(f32 a, f32 b) { f32 r; __asm__("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b)); return r; }
static inline f32 Min(f32 a, f32 b) { f32 r; __asm__("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b)); return r; }
static inline f32 Clamp(f32 v, f32 low, f32 high) { return Min(Max(v, low), high); }

/* Raises or lowers spin speed (0 to 3.5 turns per second) and throwing power (0 to 10), and lets the animation speed
 * and the leaning of the ape follow. */
void ApeThrowGame_addSpin(Self *self, f32 turn, f32 pitch, f32 fade)
{
    if (turn < 0.0f && pitch < 0.0f && self->pitch > 3.5f) turn = 0.0f;

    self->turn += turn;
    if (self->turn > 3.5f) self->turn = 3.5f;
    else if (self->turn < 0.0f) self->turn = 0.0f;

    self->pitch += pitch;
    if (self->pitch > 10.0f) self->pitch = 10.0f;
    else if (self->pitch < 0.0f) self->pitch = 0.0f;

    for (s32 i = 0; i < 3; i++) self->heading[i] = Clamp(self->heading[i] * fade, -0.0f, 0.0f);

    if (self->turn - self->rate > 0.025f) self->rate += 0.025f;
    else if (self->rate - self->turn > 0.05f) self->rate -= 0.05f;
    else self->rate = self->turn;

    if (self->turn > 1.75f) self->lean = (self->turn - 1.75f) * 1.9999999f;
    else self->lean = 0.0f;
}
