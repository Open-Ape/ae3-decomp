#include "common.h"
#include "m2c_ee_packed.h"

struct Name { s128 lo, hi; };
struct Joint { u8 pad[0x20]; s128 position; };

/* One tracked joint. The -1 fields are unset identifiers. */
struct Track {
    s128 position;
    s32 state;
    s32 a, b, c, d;
    s16 first, second, third, fourth;
    Track() : state(0), a(0), b(0), c(0), d(0), first(-1), second(-1), third(-1), fourth(-1) {}
};

struct Owner {
    u8 pad[0x40];
    u8 name[0x28];
    f32 length;
    u8 pad6C[0x10];
    s32 kind;
};

struct Target {
    struct Ops {
        u8 pad[8];
        s32 (*find)(Target *, s128);
    } *ops;
};

/* Layout inferred from the joint arrays, the two names and the reset fields. */
struct Chain {
    u8 pad0[4];
    Owner *owner;
    u8 pad8[8];
    Joint **joints;
    s32 count;
    s32 *flags;
    Track *tracks;
    u8 pad20[0x50];
    Name target;
    s128 key;
    s32 action;
    s32 result;
    u8 padA8[0x28];
    s32 step, phase, kind;
    u8 padDC[4];
    f32 length;
    s32 done;
};

struct Handler { void *unused; Chain *chain; };

extern "C" {
extern const char D_006AA810[];
extern const s128 D_006CFF30;
s32 func_0017DB94(Track *, const s128 *);
s32 func_0018A69C(const s128 *);
s32 func_0018A6FC(const s128 *, Joint **, u8);
Target *entities_find_0020B130(const Name *);
s32 func_004A0E70(const char *, const void *);
}

/* matching device: pack the comparison mask and reduce it to a single flag. */
static inline s32 IsZero(const s128 &q)
{
    s128 v = q;
    s32 result;
    asm("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(result) : "r"(m2c_ee_pceqw(v, 0)));
    return result;
}

static inline bool AreZero(const s128 &lo, const s128 &hi) { return IsZero(lo) && IsZero(hi); }

extern "C" void func_00184124(Handler *self)
{
    Chain *chain = self->chain;
    s32 &count = chain->count;
    count = IsZero(chain->key) ? 0 : func_0018A69C(&chain->key);
    if (self->chain->count) {
        self->chain->joints = new Joint *[self->chain->count];
        self->chain->flags = new s32[self->chain->count];
        Track *&tracks = self->chain->tracks;
        tracks = new Track[self->chain->count];
        for (s32 i = 0; i < self->chain->count; ++i)
            self->chain->flags[i] = 0;
        func_0018A6FC(&self->chain->key, self->chain->joints, 0);
    } else {
        self->chain->joints = 0;
        self->chain->flags = 0;
        self->chain->tracks = 0;
    }
    self->chain->phase = 0;
    if (self->chain->owner) {
        self->chain->action = func_004A0E70(D_006AA810, self->chain->owner->name);
        self->chain->kind = self->chain->owner->kind;
        self->chain->length = self->chain->owner->length;
    } else {
        self->chain->action = 1;
        self->chain->length = 0.0f;
    }
    if (!AreZero(self->chain->target.lo, self->chain->target.hi)) {
        Target *target = entities_find_0020B130(&self->chain->target);
        if (target)
            self->chain->result = target->ops->find(target, D_006CFF30);
    }
    self->chain->step = 0;
    for (s32 i = 0; i < self->chain->count; ++i) {
        s128 position = self->chain->joints[i]->position;
        func_0017DB94(&self->chain->tracks[i], &position);
    }
    self->chain->done = 0;
}
