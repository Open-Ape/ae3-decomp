/* matching device: the folder enables the VU0 vector registers. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long Pair __attribute__((mode(V2DI)));

static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }

static inline u128 setY(u128 v, f32 y)
{
    Words lo;
    /* matching device: interleave the new Y word with the original X. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    Pair hi = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (u128)__builtin_mips5900_pcpyld(hi, (Pair)lo);
}

static inline Vec normalize(Vec v)
{
    /* matching device: vf0 holds the constant vector (0, 0, 0, 1). */
    register Vec unit asm("vf0");
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    return __builtin_mips5900_vmulf(15, v, inv, d);
}

/* Layouts and names are inferred from the calls and the field accesses. */
struct Name {
    u128 low, high;
};

struct Handle {
    u16 id[8];
};

struct Body {
    u8 pad0[0x20];
    u128 position;
    u8 pad30[0x2C];
    f32 height;
};

struct Owner {
    u8 pad0[4];
    Body *body;
};

struct Follower {
    u8 pad0[0x5C];
    f32 clock;
    u8 pad60[4];
    Owner *owner;
    u8 pad68[0x18];
    u128 position;
    u8 pad90[0x2C];
    f32 height;
    u8 padC0[0x80];
    u8 heading[0x120];
    u8 spin[0x14C];
    s32 state;
    u8 pad3B0[8];
    s32 idle;
    u8 pad3BC[4];
    s32 ticks, burstTicks;
    u8 pad3C8[5];
    bool slowed;
};

extern "C" {
extern f32 D_00635488;
extern u8 D_006354FB;
extern Name D_0070C890;
void func_00165578(Handle *, const Name *, u128);
f32 func_002031EC();
void func_0020C0F8(f32, f32, f32, f32);
s32 func_002384A8();
void func_0032BD54(Follower *, s32);
void func_0032C100(Follower *);
void func_003319A4(void *, u128, f32 (*)(f32), f32);
void Octaword_fromText(Name *, const char *);
void func_00355A50(void *, u128, f32);
void func_00362178(Name *);
u128 func_0047DACC(u128, f32);
f32 func_0057F63C(f32);

static inline u128 worldPosition(Follower *self)
{
    f32 height = self->height;
    return func_0047DACC(self->position, height);
}

/* Updates the follower while it turns to the actor, winds up and finally bursts. */
void func_0032BED4(Follower *self)
{
    self->idle = 0;
    if (self->state == 3) {
        self->clock = -1.0f;
        Body *body = self->owner->body;
        u128 target = setY(body->position, body->height);
        u128 current = worldPosition(self);
        Vec offset = sub((Vec)target, (Vec)current);
        Vec dir = normalize((Vec)setY((u128)offset, 0.0f));
        func_00355A50(self->heading, (u128)dir, 8.37757874f);
    } else if (self->state == 4) {
#ifdef VERSION_SCPS_15096
        if (self->slowed && !D_006354FB)
#else
        if (self->slowed && !D_006354FB && !func_002384A8())
#endif
            self->clock = func_002031EC() <? 10.0f;
        else
            self->clock = self->clock + D_00635488;
        if (self->clock >= 10.0f)
            func_0032C100(self);
    } else if (self->state == 5) {
        func_003319A4(self->spin, 0, func_0057F63C, 0.1f);
        if (--self->burstTicks == 0) {
            Handle effect;
            {
                Name name;
                Octaword_fromText(&name, "fx_pl_mgc_genie_dance_wave");
                func_00165578(&effect, &name, worldPosition(self));
            }
            {
                Name sound = D_0070C890;
                func_00362178(&sound);
            }
            func_0020C0F8(0.4f, 3.0f, 1.5f, 0.0f);
        }
        if (--self->ticks == 0)
            func_0032BD54(self, 0);
    }
}
}
