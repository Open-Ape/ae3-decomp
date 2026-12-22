#include "common.h"
#include "m2c_ee_packed.h"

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

/* Layouts inferred from the calls and field accesses. Field names are guesses. */
struct Name {
    s128 first, second;
};
struct Actor {
    u8 pad[0x20];
    s128 position;
    u8 gap30[0x5C - 0x30];
    f32 height;
    u8 gap60[0x3D0 - 0x60];
    u8 sound[0x479 - 0x3D0];
    bool flag479, flag47A;
    u8 gap47B[0x850 - 0x47B];
    bool active;
};
struct Action {
    u8 pad[0x20];
    Actor *actor;
    u8 gap[0x34 - 0x24];
    f32 time;
    u8 gap38[0x40 - 0x38];
    Name name;
    u8 option;
    bool waiting;
};
struct Target {
    u8 pad[0x10];
    Name name;
    u8 gap[0x8C - 0x30];
    s32 busy;
};
struct Entry { u8 pad[0x60]; s32 kind; };
struct Source { u8 pad[0x10]; Name name; };
struct Game {
    u8 pad[0xB0];
    Name name;
    u8 gap[0x1D0 - 0xD0];
    Target *target;
};

extern "C" {
Source *func_0020BA94();
Entry *func_00235290(const Name *);
void func_0033E60C(Actor *);
s32 func_0033F318(Actor *, s32, s32);
s32 func_003439A0(Actor *, s32);
s32 func_00343800(Actor *);
void func_00345570(Actor *, f32);
void func_00349DF4(void *, s128, s32);
extern f32 D_00635488;
extern Game *D_00697210;
}

static inline s128 SetY(s128 v, f32 y)
{
    s128 low;
    /* matching device: insert the new Y before restoring the upper pair. */
    __asm__("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), low);
}

static inline bool Same(const Name &name, const Target *target)
{
    return Equal(name.first, target->name.first) && Equal(name.second, target->name.second);
}

static inline bool Differs(const Name &name, const Target *target)
{
    return !Same(name, target);
}

extern "C" s32 func_0059F870(Action *self)
{
    Actor *actor = self->actor;
    self->time += D_00635488;
    func_00345570(actor, 0.0f);
    if (self->waiting && !func_00343800(actor)) {
        self->waiting = false;
        func_0033E60C(actor);
    }
    func_00349DF4(actor->sound, SetY(actor->position, actor->height), 0);

    bool done = false;
    Target *target = D_00697210->target;
    if (!target || !target->busy) {
        done = true;
    } else {
        Entry *entry = func_00235290(&D_00697210->name);
        if (!entry || entry->kind != 1)
            done = true;
        Name name = func_0020BA94()->name;
        if (Differs(name, target)) {
            self->name = name;
            done = true;
        }
        if (self->time > D_00635488 * 15.0f && func_003439A0(actor, 29)) {
            actor->flag479 = actor->flag47A = true;
            done = true;
        }
    }
    if (done) {
#ifndef VERSION_SCPS_15096
        if (self->option)
            actor->active = true;
#endif
        return func_0033F318(actor, 6, self->option);
    }
    return 0;
}
