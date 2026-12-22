#include "common.h"

struct Actor;
struct Random;
struct Handler { s32 fn, delta; };
struct Clip { s128 data[3]; };
struct Timer {
    f32 time, length;
    f32 (*curve)(f32);
    f32 start, end, value;
};
struct Target {
    u8 pad[0x110];
    Timer first;
    u8 pad128[0xD8];
    u8 data[0x10];
    s128 vector;
    u8 pad220[0x20];
    Timer second;
};
struct Link { u8 pad[0x38]; Target *target; };
struct Self {
    u8 pad[0x20];
    Actor *actor;
    u8 pad24[8];
    Link *link;
    Handler next;
};

extern "C" {
extern const char D_0070D540[];
extern Random D_00698E48;
extern f32 D_00635488;
extern const Handler D_0070D530, D_0070D538;
void func_00596680(Self *);
s32 func_00344E14(Actor *);
void func_00350FA8(Clip *, const char *);
f32 func_0036F548(Random *, f32, f32);
void *func_00344DA0(Actor *);
void *func_0031AF8C(void *, Clip *, s32, f32);
s128 func_0044BD3C(f32, f32, f32, f32);
f32 func_0057F64C(f32);
f32 func_0057F658(f32);
void func_003319A4(void *, s128, f32 (*)(f32), f32);
void func_00596A34(Target *, u8);
s32 func_00344480(Actor *);
s32 func_00351218(Self *);

#ifdef VERSION_SCPS_15096
typedef float Vec4 __attribute__((vector_size(16)));

/* A random number between two limits, drawn from the VU0 generator. */
static inline f32 random_between(f32 low, f32 high)
{
    /* matching device: the constant and the drawn number have fixed VU registers. */
    register Vec4 one asm("vf0");
    register Vec4 drawn asm("vf1");
    f32 unit;
    /* matching device: draw with an asm statement, so that the subtraction follows directly. */
    __asm__ volatile("vrnext.x %0,R" : "=j"(drawn));
    drawn = __builtin_mips5900_vsubbc(1, drawn, one, 8, drawn);
    /* matching device: read the low vector word as a float. */
    __asm__("sll %0,%1,0" : "=r"(unit) : "r"(drawn));
    return low + (high - low) * unit;
}
#endif

/* matching device: -fno-sched-interblock keeps each handler address load in its own arm. */
s32 func_005962D8(Self *self)
{
    Actor *actor = self->actor;
    func_00596680(self);
#ifdef VERSION_SCPS_15096
    Clip clip;
    s32 done = func_00344E14(actor);
    /* matching device: the clip address is passed on ahead of the branch. */
    register Clip *name asm("a0") = &clip;
    if (done) {
        func_00350FA8(name, D_0070D540);
        s32 frames = (s32)random_between(3.0f, 10.0f);
        f32 zero = 0.0f;
#else
    if (func_00344E14(actor)) {
        Clip clip;
        f32 zero = 0.0f;
        func_00350FA8(&clip, D_0070D540);
        s32 frames = (s32)func_0036F548(&D_00698E48, 3.0f, 10.0f);
#endif
        func_0031AF8C(func_00344DA0(actor), &clip, frames, 1.0f);
        Target *target = self->link->target;
        u8 *data = target->data;
        s128 v = func_0044BD3C(1.0f, zero, 1.0f, zero);
        target->vector = 0;
        func_003319A4(data, v, func_0057F64C, D_00635488 * 12.0f);
        f32 length = D_00635488 * 40.0f;
        target->second.time = zero;
        f32 time;
        target->second.start = 1.0f;
        target->second.length = length;
        /* matching device: the unused memory operand keeps the first store to time. */
        asm("min.s %0,%1,%2" : "=f"(time) : "f"(zero), "f"(length), "m"(target->second.time));
        target->second.time = time;
        target->second.curve = func_0057F658;
        target->second.end = 1.0f;
        Target *next = self->link->target;
        target->first.start = zero;
        target->second.value = 2.0f;
        target->first.value = -5.0f;
        target->first.end = zero;
        target->first.length = length;
        target->first.time = time;
        target->first.curve = func_0057F658;
        func_00596A34(next, 1);
#ifdef VERSION_SCPS_15096
        s32 arrived = func_00344480(actor);
        /* matching device: both handler addresses are formed ahead of the branch. */
        const Handler *stay = &D_0070D530;
        const Handler *turn = &D_0070D538;
        if (arrived) {
            s32 fn = stay->fn, delta = stay->delta;
            self->next.fn = fn;
            self->next.delta = delta;
        } else {
            s32 fn = turn->fn, delta = turn->delta;
            self->next.fn = fn;
            self->next.delta = delta;
        }
#else
        if (func_00344480(actor)) {
            const Handler *h = &D_0070D530;
            s32 fn = h->fn, delta = h->delta;
            self->next.fn = fn;
            self->next.delta = delta;
        } else {
            const Handler *h = &D_0070D538;
            s32 fn = h->fn, delta = h->delta;
            self->next.fn = fn;
            self->next.delta = delta;
        }
#endif
        return func_00351218(self);
    }
    return 0;
}
}
