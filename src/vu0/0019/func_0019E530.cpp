/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

/* Hit fields inferred from the five-quadword copy and the duplicate check. */
struct Hit {
    s128 direction, position;
    f32 amount;
    u8 pad24[12];
    s128 kind;
    s64 id;
    u8 pad48[8];
};
struct History { Hit entry[8]; s32 next; };
/* Passed by value: the caller builds the copy and hands over its address. */
struct Name {
    Words v[2];
    Name(const Name &o)
    {
        v[0] = o.v[0];
        v[1] = o.v[1];
    }
};
struct Body { u8 gap[0x40]; s128 position; Vec facing; };
struct Settings { u8 gap[0x23C]; f32 extra; };
struct State {
    virtual void slot0();
    virtual void slot1();
    virtual s32 get();
};
struct Owner { u8 gap[4]; State *state; };
struct Actor {
    u8 gap[0x1C];
    Settings *settings;
    Body *body;
    u8 gap24[0x5C];
    History hits;
    Hit last;
    u8 gap360[0x298];
    s32 disabled;
    u8 gap5FC[0x60];
    u8 state[0x78];
    bool guarded;
    s32 guard;
    u8 gap6DC[8];
    f32 health;
    u8 gap6E8[0x108];
    u8 trigger[0xE0];
    u8 childOwner[0x10], child[0x10];
};

extern "C" {
s32 func_0044BE58(History *, Hit *);
s32 func_001807B8(void *);
s32 func_00275E14(Body *);
s32 func_00188A48(void *, void *, void *, s32, Hit *);
extern s32 D_0063F378[];
extern const Name D_006D2A80;
s32 func_0018953C(Owner *, s32);
s32 func_0020D244(s128, s128, f32, f32);
void func_00239630(void *);
s32 func_004C43BC(f32);
void func_00180A5C(void *, s32);
void func_0019DC14(Name, s128, f32);
}

static inline Vec normalized(Vec v)
{
    /* matching device: use the constant W lane of vf0 for the numerator. */
    register Vec zero asm("vf0");
    /* The squared length and the unit vector are one variable, so the result takes the length register. */
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(zero, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

static inline f32 dot(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 result;
    /* matching device: extract the low word of the packed dot product. */
    asm("sll %0,%1,0" : "=r"(result) : "r"(d));
    return result;
}

/* Records a hit once, passes the outer parts on to the carried object, applies the damage and picks the reaction. */
extern "C" s32 func_0019E530(Actor *self, Owner *owner, void *source, s32 part, Hit *hit)
{
    s32 count = func_00275E14(self->body);
    s32 outer = part >= count;
    if (outer) {
        void *childOwner = self->childOwner;
        void *child = self->child;
        func_00188A48(child, childOwner, source, part - count, hit);
    }
    History *ring = &self->hits;
    if (!func_0044BE58(ring, hit))
        return 0;
    s32 index = self->hits.next;
    s32 slot = ring->next;
    self->hits.next = index == 7 ? 0 : index + 1;
    ring->entry[slot] = *hit;
    if (!func_001807B8(source))
        return 0;
    if (self->disabled)
        return 0;

    self->last = *hit;
    f32 amount = hit->amount;
    if (owner->state->get() != 5
        && (outer || dot(self->body->facing, normalized((Vec)self->last.direction)) > 0.0f)) {
        s128 direction = hit->direction;
        s128 position = hit->position;
        func_0020D244(position, direction, amount, 1.6f);
        func_00239630(self->trigger);
        amount += self->settings->extra;
    } else {
        s128 position = self->body->position;
        func_0019DC14(D_006D2A80, position, 1.0f);
    }
    bool protect = self->guarded && self->guard == 0;
    self->health -= amount;
    if (self->health <= 0.0f && !protect) {
        self->health = 0.0f;
        func_0018953C(owner, 3);
    } else {
        func_00180A5C(self->state, D_0063F378[func_004C43BC(amount)]);
    }
    return 1;
}
