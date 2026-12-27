#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables VU0 arithmetic. */
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));
/* matching device: vf0.w provides the numerator for the reciprocal square root. */
register Vec unit asm("vf0");

struct Name {
    s128 word[2];
    Name(const Name &other) { __builtin_memcpy(this, &other, sizeof(Name)); }
};

/* Player body layout inferred from the movement handlers and the state change in 00551830. */
/* The class of src/vu0_nzd/002D/movement_states.cpp, with its member names. */
struct Self {
    u8 pad0[0x220];
    Vec facing, motion;
    u8 pad240[0x440];
    Vec worldInput;
    u8 pad690[0x20];
    Vec rightInput;
    u8 pad6C0[0x14];
    f32 speed, rightSpeed;
    u8 pad6DC[0x18];
    u32 flags;
    u8 pad6F8[0x14];
    s32 frames;
    u8 pad710[8];
    bool active;
    u8 pad719[3];
    f32 timer;
    u8 pad720[0x20];
    void (*next)(Self *);
};

extern "C" {
extern Name D_006FE820, D_006FE840, D_006FE860, D_006FE880, D_006FE8A0;
/* matching device: a by-value name passes its stack address in the first word argument. */
void mgsCamera_endView(Name, s32);
void MGSPlayerBody_stateStandOrRun(Self *);
/* matching device: the second pointer in the matched definition receives the name copy. */
f32 MGSPlayerBody_playMotion(Self *, Name, f32, f32) throw();
}

static inline Vec scale(Vec v, f32 factor)
{
    return __builtin_mips5900_vmulf(15, v, factor, v);
}

static inline Vec normalized(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    /* matching device: group the two horizontal adds to keep the state update in one scheduling region. */
    asm("vaddy.xyw %0,%0,%0y\n\tvaddz.xyzw %0,%0,%0z" : "+j"(d));
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    return __builtin_mips5900_vmulf(15, v, inv, v);
}

/* Test function of unfinished builds: while both jump buttons are held, the sticks move the player freely, up and down
 * with the right one. */
extern "C" void MGSPlayerBody_stateFlyFreely(Self *self)
{
    if (self->timer == 0.0f)
        MGSPlayerBody_playMotion(self, D_006FE820, 1.0f, 0.0f);
    self->flags |= 0x320;
    self->flags &= 0xB68FBFFE;
    mgsCamera_endView(D_006FE840, 2);
    mgsCamera_endView(D_006FE860, 2);
    mgsCamera_endView(D_006FE880, 2);
    mgsCamera_endView(D_006FE8A0, 2);

    f32 zero = 0.0f;
    Vec step = self->worldInput;
    /* matching device: keep the stick read separate from the other vector loads. */
    Vec stick = *(volatile Vec *)&self->rightInput;
    f32 speed = self->speed;
    Words zw;
    /* matching device: build the upper pair before the rightSpeed read. */
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(zero), "r"(zero), "m"(self->rightSpeed));
    Vec motion = self->motion;
    Pair upper = __builtin_mips5900_pcpyud((Pair)stick, (Pair)(u128)0);
    /* matching device: defer the rightSpeed load until the upper stick pair is ready. */
    asm("" : "+m"(self->rightSpeed) : "r"(upper));

    Vec turn = scale(step, 0.2f);
    f32 z;
    /* matching device: extract Z on the same side of the rightSpeed dependency as the multiply. */
    asm("sll %0,%1,0" : "=r"(z) : "r"(upper), "m"(self->rightSpeed));
    f32 rightSpeed = self->rightSpeed;
    self->active = false;
    f32 y = z * rightSpeed * -4.0f;
    step = __builtin_mips5900_vmulf(15, step, speed, step);
    step = __builtin_mips5900_vmulf(15, step, 4.0f, step);
    motion = __builtin_mips5900_vadd(15, motion, step, motion);
    self->motion = motion;

    Words xy;
    /* matching device: pack the vertical contribution from scalar words. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(zero));
    Vec vertical = (Vec)__builtin_mips5900_ppacw(zw, xy);
    self->motion = __builtin_mips5900_vadd(15, self->motion, vertical, self->motion);
    self->frames = 10;
    if (speed != 0.0f)
        self->facing = normalized(__builtin_mips5900_vadd(15, scale(self->facing, 0.79999995f), turn, turn));

    self->flags |= 0x10;
    self->next = MGSPlayerBody_stateStandOrRun;
    self->timer = 0.0f;
}
