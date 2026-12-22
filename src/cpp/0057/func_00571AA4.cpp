// func_00571AA4: answers a hit on the actor. Hits already in the history and hits of the ignored kind have no effect.
// Otherwise the hit is recorded and scaled, its damage is added to the actor's stun or taken from its guard, and the
// listener decides whether it also costs health. Returns what the attacker should do next.
#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: reduce four equal lanes to a single flag. */
static inline s32 equal(s128 a, s128 b, s128 zero)
{
    s128 halves;
    asm("ppach %0,%1,%2" : "=r"(halves) : "r"(zero), "r"(m2c_ee_pceqw(a, b)));
    s32 result;
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(~(u64)halves));
    return result;
}

typedef short v8hi __attribute__((vector_size(16)));
struct Mask {
    u32 bits;
    bool has(s32 bit) const { return bits & (1 << bit); }
};
struct Hit {
    s128 direction, position;
    f32 amount;
    s128 kind, id;

    Hit(const Hit &o)
    {
        const s128 *from = (const s128 *)&o;
        s128 a = from[0], b = from[1], c = from[2], d = from[3], e = from[4];
        s128 *to = (s128 *)this;
        to[0] = a;
        to[1] = b;
        to[2] = c;
        to[3] = d;
        to[4] = e;
    }
    void operator=(const Hit &o)
    {
        const s128 *from = (const s128 *)&o;
        s128 a = from[0], b = from[1], c = from[2], d = from[3], e = from[4];
        s128 *to = (s128 *)this;
        to[0] = a;
        to[1] = b;
        to[2] = c;
        to[3] = d;
        to[4] = e;
    }
    Hit() {}
};
struct History {
    Hit entries[8];
    s32 next;
};
struct Source {
    u8 pad[0x48];
    s32 group;
};
struct Listener {
    virtual void v0();
    virtual void v1();
    virtual s32 onHit(Source *, Hit *);
};
struct Actor {
    u8 pad[0xC];
    s32 flags;
    u8 pad10[0x34];
    f32 health, guard, stun;
    u8 pad50[2];
    bool weak;
};
struct Table;
struct Record {
    s128 effect;
};
struct Receiver {
    u8 pad[0x60];
    Actor *actor;
    Listener *listener;
    Table *table;
    u8 pad6C[4];
    History history;
};

extern "C" {
extern const s128 D_00707EE0, D_00707EF0;
extern s8 D_0072D510;
extern Mask D_0072D518;
void func_0020AD90(Mask *, s32, s32, s32, s32);
s32 func_0044BE58(History *, Hit *);
Record *func_00208CE8(Table *, Hit *);
u8 func_00207F84();
void func_00310624(Actor *, f32);
}

extern "C" s32 func_00571AA4(Receiver *self, Source *source, s32 type, Hit *hit)
{
    /* The set of ignored groups is a function-local static, built on first use. */
    if (!D_0072D510) {
        func_0020AD90(&D_0072D518, 3, 4, 0, 0);
        *(volatile s8 *)&D_0072D510 = 1;
    }
    if (!self->listener || !func_0044BE58(&self->history, hit))
        return 0;
    s128 zero = 0;
    if (equal(func_00208CE8(self->table, hit)->effect, D_00707EE0, zero))
        return 0;
    History *history = &self->history;
    s32 index = self->history.next;
    s32 slot = history->next;
    self->history.next = index == 7 ? 0 : index + 1;
    Hit taken = *hit;
    /* matching device: add the byte offset before the history's address. */
    *(Hit *)(slot * sizeof(Hit) + (u32)history) = taken;
    if (func_00207F84()) {
        if (equal(taken.kind, D_00707EF0, zero) && type == 1)
            taken.amount *= 3.0f;
    } else if (self->actor->weak) {
        taken.amount *= 1.5f;
    }
    f32 amount = taken.amount;
    if (!D_0072D518.has(source->group)) {
        Actor *actor = self->actor;
        if (actor->stun > 0.0f)
            func_00310624(actor, amount);
        else
            actor->guard -= amount;
    }
    if (self->actor->flags & 0x10)
        return 3;
    s32 answer = self->listener->onHit(source, &taken);
    if (answer == 1) {
        self->actor->health -= taken.amount;
        return taken.amount == 0.0f ? 2 : 1;
    }
    return answer == 2 ? 3 : 2;
}
