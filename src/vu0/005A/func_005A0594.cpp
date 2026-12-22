/* matching device: -mvu0-use-vf1-vf31 enables the vector builtins. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));

/* matching device: vf0.w is the numerator of the reciprocal square root. */
register Vec unit asm("vf0");

/* Layouts inferred from the calls and field accesses. Field names are guesses. */
struct Name {
    s128 first, second;
};
struct Actor {
    u8 pad[0xE0];
    Vec facing;
    u8 padF0[0x46C - 0xF0];
    f32 time;
    u8 pad470[0x479 - 0x470];
    bool flag479, flag47A;
    u8 pad47B[0x840 - 0x47B];
    s32 mode;
    u8 pad844[0x850 - 0x844];
    bool active;
};
struct Action {
    u8 pad[0x20];
    Actor *actor;
    u8 pad24[0x40 - 0x24];
    Name name;
    bool listening;
    u8 pad61[3];
    f32 time;
    u8 pad68[4];
    f32 speed;
};
struct Source {
    u8 pad[0x10];
    Name name;
};
struct Meter {
    virtual void f0();
    virtual void Set(f32 value);
};

extern "C" {
extern f32 D_00635488;
extern u8 D_00697218;
void func_00345570(Actor *, f32);
Source *func_0020BA94();
Name *func_003216DC();
Meter *func_003216E8();
s32 func_00350988();
s32 func_003439A0(Actor *, s32);
s32 func_0033F318(Actor *, s32, s32);
s128 func_003544E0();
void func_00355934(Vec *, Vec);
s32 func_005A083C(Action *);
}

/* Nonzero when both quadwords are equal. */
static inline s32 Equal(s128 a, s128 b)
{
    m2c_ee_v4si same = __builtin_mips5900_pceqw((m2c_ee_v4si)a, (m2c_ee_v4si)b);
    m2c_ee_v8hi packed = __builtin_mips5900_ppach((m2c_ee_v8hi)(s128)0, (m2c_ee_v8hi)same);
    s128 wide = (s128)packed;
    u64 low = wide;
    s32 equal;
    /* matching device: nor and sltiu reduce the packed mask to 0 or 1. */
    __asm__("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(equal) : "r"(low));
    return equal;
}

static inline bool Same(const Name &a, const Name &b)
{
    return Equal(a.first, b.first) && Equal(a.second, b.second);
}

static inline bool Differs(const Name &a, const Name &b)
{
    return !Same(a, b);
}

static inline s128 SetY(s128 v, f32 y)
{
    s128 low;
    /* matching device: insert the new Y before restoring the upper pair. */
    __asm__("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), low);
}

static inline Vec Normalize(Vec v)
{
    Vec sum = __builtin_mips5900_vmul(15, v, v, v);
    sum = __builtin_mips5900_vaddbc(11, sum, sum, 2, sum);
    sum = __builtin_mips5900_vaddbc(15, sum, sum, 4, sum);
    f32 inverse = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, sum, 1));
    return __builtin_mips5900_vmulf(15, v, inverse, v);
}

static inline bool Audible()
{
    return !func_00350988() && D_00697218;
}

/* Guides the actor along the target name until it changes or the input ends. */
extern "C" s32 func_005A0594(Action *self)
{
    bool done = false;
    s32 option = 0;
    Actor *actor = self->actor;
    self->time += D_00635488;
    func_00345570(actor, 0.0f);
    Name name = func_0020BA94()->name;
    if (Differs(name, *func_003216DC())) {
        done = true;
        self->name = name;
    }
    if (self->listening) {
        if (!Audible())
            done = true;
    } else if (func_003439A0(actor, 12)) {
        done = true;
        option = 1;
    }
    if (done)
        return func_0033F318(actor, 4, option);

    func_00355934(&actor->facing, Normalize((Vec)SetY(func_003544E0(), 0.0f)));
    bool active;
    if (func_003439A0(actor, 11)) {
        actor->mode = 7;
        active = true;
    } else {
        actor->mode = 14;
        active = false;
    }
    actor->active = active;
    /* matching device: form the speed reference before selecting the target. */
    f32 &speed = self->speed;
    f32 target = active ? 4.875f : 14.624999f;
    f32 step = (target - self->speed) * 0.2f;
    speed += step;
    func_003216E8()->Set(self->speed);
    if (D_00635488 * 15.0f < self->time && (actor->time >= 10.0f || func_003439A0(actor, 27))) {
        actor->flag479 = actor->flag47A = true;
        return func_0033F318(actor, 6, 1);
    }
    if (Audible())
        return func_005A083C(self);
    return 0;
}
