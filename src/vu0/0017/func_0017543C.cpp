/* matching device: -mvu0-use-vf1-vf31 for the position update. */
#include "common.h"

typedef int Words __attribute__((vector_size(16)));
typedef short Halves __attribute__((vector_size(16)));

/* matching device: compare four packed words and pack the comparison mask into the low 64 bits. */
static inline s32 equalHalf(s128 a, s128 b)
{
    Words mask = __builtin_mips5900_pceqw((Words)a, (Words)b);
    Halves packed = __builtin_mips5900_ppach((Halves)(s128)0, (Halves)mask);
    s128 full = (s128)packed;
    u64 bits = full;
    s32 result;
    u64 n = ~bits;
    /* matching device: reduce the packed comparison to a single flag. */
    __asm__("sltiu %0,%1,1" : "=r"(result) : "r"(n));
    return result;
}

struct Name { s128 lo, hi; };
typedef float Vec __attribute__((vector_size(16)));

/* Inferred from the handle, callbacks and movement routines. */
struct Source {
    u8 pad[0x4C];
    u32 state;
    bool valid() const { return state < 2; }
};
struct Handle { Source *ptr; s32 generation; };
struct Body { u8 pad[0x40]; s128 position, direction; };
struct Header {
    u8 pad[0x20];
    Name name;
    bool same(const Name &n) const
    {
        return equalHalf(name.lo, n.lo) && equalHalf(name.hi, n.hi);
    }
    /* matching device: invert the comparison before testing the result. */
    bool different(const Name &n) const { return !same(n); }
};
struct Walker;
struct Actor {
    u8 pad[0x10];
    Header *header;
    Body *body;
    u8 pad18[0x4C - 0x18];
    Walker *walker;
    u8 pad50[0x38];
    f32 height;
    u8 pad8C[4];
    bool active;
    u8 pad91[0x160 - 0x91];
    Handle source;
    u8 pad168[0x1A0 - 0x168];
    s128 target;
    u8 pad1B0[0x230 - 0x1B0];
    s128 position;
};
struct Part;
struct Step;
struct Methods {
    u8 pad[8];
    s32 (*status)(Part *);
    u8 pad0C[0x28 - 0xC];
    s32 (*update)(Part *, Step *);
    u8 pad2C[4];
    s32 (*start)(Part *, Step *);
    u8 pad34[12];
    s32 (*advance)(Part *, Step *);
};
struct Part { Methods *vt; };
struct Step { Part *action, *test; s32 value; };
struct Self {
    u8 pad[8];
    Actor *actor;
    u8 pad0C[0x4B0 - 0xC];
    Step first, primary;
    u8 pad4C8[0xC];
    Step second, last;
    u8 pad4EC[0x580 - 0x4EC];
    u8 state[4];
};

extern "C" {
extern const Name D_006CE710;
s32 EntityHandle_isValid(Handle *);
Source *func_0020B468(Handle *);
void func_00184520(void *, const s128 *, const s128 *, const s128 *);
s128 func_00174998(Self *, Vec *, f32);
s128 func_00186868(Walker *, const s128 *);
void func_00276234(Body *, s128 *);
void func_002782E0(Body *);
s128 func_0044BD3C(f32, f32, f32, f32);

s32 func_0017543C(Self *self)
{
    Name name;
    s128 direction, input, adjusted;
    Vec diff;
    s128 result;

    Step *primary = &self->primary;
    Part *part = primary->action;
    part->vt->start(part, primary);
    if (!EntityHandle_isValid(&self->actor->source) || !func_0020B468(&self->actor->source)->valid()) {
        Actor *actor = self->actor;
        direction = actor->body->direction;
        s128 *target = &actor->target;
        func_00184520(self->state, &actor->position, &direction, target);
    }

    Step *last = &self->last;
    part = self->first.action;
    part->vt->update(part, &self->first);
    part = self->second.action;
    part->vt->advance(part, &self->second);
    part = last->action;
    part->vt->advance(part, last);

    func_002782E0(self->actor->body);
    input = self->actor->body->position;
    adjusted = func_00186868(self->actor->walker, &input);
    func_00276234(self->actor->body, &adjusted);

    if (last->test->vt->status(self->last.test) == 1)
        return 0;
    if (primary->test->vt->status(self->primary.test) == 1) {
        Header *header = self->actor->header;
        s128 lo = D_006CE710.lo;
        s128 hi = D_006CE710.hi;
        /* matching device: keep the header and both name halves live before the copy. */
        asm("" : "+r"(header), "+r"(lo), "+r"(hi));
        name.lo = lo;
        name.hi = hi;
        if (!header->different(name))
            return 0;
    }

    Actor *actor = self->actor;
    f32 height = actor->height;
    s128 pos = actor->body->position;
    s128 shift = func_0044BD3C(0.0f, height, 0.0f, 0.0f);
    diff = __builtin_mips5900_vsub(15, (Vec)pos, (Vec)shift, (Vec)pos);
    s128 moved = func_00174998(self, &diff, 100.0f);
    result = (s128)__builtin_mips5900_vadd(15, (Vec)moved, (Vec)shift, (Vec)moved);
    if (self->actor->active)
        func_00276234(self->actor->body, &result);
    return 0;
}
}
