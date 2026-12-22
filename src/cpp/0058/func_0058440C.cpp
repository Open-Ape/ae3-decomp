#include "common.h"
#include "m2c_ee_packed.h"

namespace {

/* Layouts are inferred from the calls and the field accesses. */
struct Actor { u8 pad[0x48C]; u32 flags; u8 pad490[0x850 - 0x490]; u8 aiming; };
struct Body { u8 pad[0x2B0]; u8 visible; };
struct Handle { u8 pad[8]; Body *body; };
struct Key { u8 pad[0x10]; s128 name; };
struct Timer { void (**vtable)(Timer *); };
struct Info {
    u8 pad[4];
    Actor *actor;
    u8 pad8[0x58];
    Timer timer;
    u8 pad64[0x10];
    s32 count;
    u8 pad78[0x54];
    s32 delay;
};
struct Action { u8 pad[0x20]; Actor *actor; Key *key; u8 pad28[0x10]; Info *info; };

/* matching device: reduce the lane mask of the 128-bit comparison to a flag. */
static inline s32 same(s128 a, s128 b)
{
    s128 t = m2c_ee_pceqw(a, b);
    s32 r;
    asm("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(r) : "r"(t));
    return r;
}

}

extern "C" {
extern const s128 D_0070A380, D_0070A390, D_0070A3A0, D_0070A3B0, D_0070A3C0;
Handle *func_00344D90(Actor *);
s32 func_00343800(Actor *);
s32 func_00326F64(Info *, s32);
s32 func_00325F08(Info *);
s32 func_003439A0(Actor *, s32);
s32 func_00326EF0(Info *);
void func_005845F4(Action *);
void func_00326FB8(Action *);
}

/* True when a shot is due and the actor may take it without aiming. */
static inline bool ready(Info *info)
{
    bool r = false;
    if (info->delay <= 0 && info->count >= 5 && !func_00343800(info->actor))
        r = !info->actor->aiming;
    return r;
}

/* Runs one step of the shooting action and returns the action that follows, or 0 to stay. */
extern "C" s32 func_0058440C(Action *self)
{
    Actor *actor = self->actor;
    s128 name = self->key->name;
    if (!(same(name, D_0070A380) || same(name, D_0070A390) || same(name, D_0070A3A0)
          || same(name, D_0070A3B0) || same(name, D_0070A3C0)))
        func_00344D90(actor)->body->visible = 0;

    s32 next = 0;
    if (!(actor->flags & 0x1000)) {
        Info *info = self->info;
        (*info->timer.vtable[0])(&info->timer);
        if (ready(self->info))
            next = func_00326F64(self->info, 0);
        else if (func_00325F08(self->info))
            next = func_00326F64(self->info, 1);
        else if (func_003439A0(actor, 4) && actor->aiming)
            next = func_00326EF0(self->info);
        else
            func_005845F4(self);
        /* matching device: empty; the extra use gives `next` the lower saved register. */
        asm("" : "+r"(next));
        if (next)
            return next;
    }
    func_00326FB8(self);
    return 0;
}
