/* Field names are inferred from access offsets and use. */
/* matching device: -Os -G0 -fforce-addr -fno-strict-aliasing for instruction order and register allocation. */
#include "common.h"
#include "mmi.h"
struct Key {
    s128 a, b;
    bool nonempty() const { return !empty(); }
    bool empty() const { return EQ128_ZERO(a) && EQ128_ZERO(b); }
};
struct Entry;
struct Data { u8 pad[4]; u8 flag; };
struct Item { Data *(**vt)(Item *, s128); };
struct Actor {
    u8 pad[0x200];
    Key key;
    u8 gap[0x240];
    Item *item;
    u8 gap464[16];
    bool active;
    u8 status;
    u8 gap476[0x1CE];
    s32 value;
};
struct State { u8 pad[0x14]; Actor *actor; u8 gap[0x2C]; s32 saved; };
extern "C" {
Entry *func_0020B150(const Key *);
void *func_0020B3F4(void *, void *);
s32 func_0020B470(void *);
extern s128 D_007158D0;
}

extern "C" void func_005BAE18(State *self)
{
    Actor *actor = self->actor;
    if (!actor->active) {
        s32 val = actor->value;
        bool on = true;
        /* matching device: delay the flag store until val is available. */
        __asm__("" : "+r"(on) : "r"(val));
        actor->active = on;
        self->saved = val;
        /* matching device: keep the two zeroed key halves on the stack. */
        Key zero;
        zero.a = zero.b = 0;
        if (actor->key.nonempty())
            func_0020B3F4(&self->actor->item, func_0020B150(&actor->key));
        if (func_0020B470(&self->actor->item)) {
            Item *item = self->actor->item;
            Data *data = item->vt[2](item, D_007158D0);
            self->actor->status = data->flag;
        }
    }
}
