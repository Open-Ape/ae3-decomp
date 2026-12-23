/* matching device: -mvu0-use-vf1-vf31 for the position arithmetic. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));

/* Layouts inferred from the step handlers, the effect setup and the position updates. */
struct Name {
    u128 lo, hi;
    Name(const Name &n) : lo(n.lo), hi(n.hi) {}
    Name() {}
};
/* A second 32-byte text type, copied from a name. */
struct Text {
    u128 lo, hi;
    Text() {}
    Text(const Name &n) : lo(n.lo), hi(n.hi) {}
};
struct Matrix { s128 x, y, z, w; };
struct Handle { char id[4]; };
struct Part;
struct Step;
struct Methods {
    u8 pad[8];
    s32 (*status)(Part *);
    u8 pad0C[0x40 - 0xC];
    s32 (*advance)(Part *, Step *);
};
struct Part { Methods *vt; };
struct Step { Part *action, *test; s32 value; };
struct Anchor { u8 pad[0x4C]; s32 state; };
struct Walker;
struct Body { u8 pad[0x40]; s128 position; };
struct Header { u8 pad[0x254]; s32 sound; };
struct Actor {
    u8 pad[0x10];
    Header *header;
    Body *body;
    u8 pad18[0x4C - 0x18];
    Walker *walker;
    u8 pad50[0x88 - 0x50];
    f32 height;
    u8 pad8C[4];
    bool active;
    u8 pad91[0xA8 - 0x91];
    f32 health, damage;
    u8 padB0[0x10];
    f32 time;
    u8 padC4[0x200 - 0xC4];
    Matrix transform;
    u8 pad240[0x8C8 - 0x240];
    Anchor *anchor;
};
struct Self {
    u8 pad[8];
    Actor *actor;
    u8 pad0C[0x4C8 - 0xC];
    Step primary;
    u8 pad4D4[0xC];
    Step last, first;
    u8 pad4F8[0xC];
    Step second;
    u8 pad510[0xC];
    Step third;
    u8 pad528[0x620 - 0x528];
    Step fourth;
    u8 pad62C[0x664 - 0x62C];
    u8 sequence[4];
};

extern "C" {
extern const f32 D_00635488;
extern const Name D_006CE6A0, D_006CE6C0, D_006CE6E0;
s32 func_0018BFA4(void *, const Matrix *);
void func_0020CCB0(Anchor *);
const void *func_004A06CC();
Matrix func_00277E6C(Body *, const void *);
void func_0020A7C8(s128 *, s32, s32, s32);
Handle *func_0016563C(Handle *, const Name &, const Matrix *);
s32 func_0036252C(const Text &, s128, s32, s32, s32, s32, s32, f32);
void func_0017C39C(void *, s32);
void func_002782E0(Body *);
s128 func_00186868(Walker *, s128 *);
void func_00276234(Body *, s128 *);
s128 func_0044BD3C(f32, f32, f32, f32);
s128 func_00174998(Self *, Vec *, f32);
}

static inline void advance(Step *step)
{
    Part *part = step->action;
    part->vt->advance(part, step);
}

/* matching device: an empty statement ahead of the first name keeps its address load out of the branch
   delay slot, so the slot is filled from the other arm. */
static inline const Name &strong(const Name &name)
{
    asm("");
    return name;
}

static inline Handle spawn(const Name &name, const Matrix &world)
{
    Handle handle;
    Text copy;
    const Matrix *place = &world;
    u128 lo = name.lo, hi = name.hi;
    /* matching device: finish the first copy of the name before the second one starts. */
    asm("" : "+r"(lo), "+r"(hi) : : "memory");
    copy.lo = lo;
    /* matching device: form the matrix argument between the two stores, so both arms share this tail. */
    asm("" : "+r"(place) : "m"(copy.lo));
    copy.hi = hi;
    func_0016563C(&handle, name, place);
    return handle;
}

/* More damage than this gives the large effect. */
#ifdef VERSION_SCPS_15096
#define STRONG_HIT 10.0f
#else
#define STRONG_HIT 11.0f
#endif

extern "C" s32 func_00174FE4(Self *self, void *ctx)
{
    func_0018BFA4(self->sequence, &self->actor->transform);
    advance(&self->primary);
    Anchor *anchor = self->actor->anchor;
    if (anchor) {
        func_0020CCB0(anchor);
        self->actor->time -= D_00635488;
        if (anchor->state == 4 || self->actor->time < 0.0f) {
            const void *joint = func_004A06CC();
            Matrix world = func_00277E6C(self->actor->body, joint);
            func_0020A7C8(&world.w, 0, self->actor->header->sound, 0);
            self->actor->damage > STRONG_HIT ? spawn(Name(strong(D_006CE6A0)), world) : spawn(Name(D_006CE6C0), world);
            func_0036252C(Text(D_006CE6E0), world.w, 64, 64, 0, 0, 0, 1.0f);
            func_0017C39C(ctx, 6);
        }
    } else {
        advance(&self->fourth);
        advance(&self->last);
        advance(&self->first);
        advance(&self->second);
        advance(&self->third);
    }
    func_002782E0(self->actor->body);
    if (self->actor->health > 0.0f) {
        s128 input = self->actor->body->position;
        s128 adjusted = func_00186868(self->actor->walker, &input);
        func_00276234(self->actor->body, &adjusted);
        Step *last = &self->last;
        if (last->test->vt->status(self->last.test) != 1) {
            Actor *actor = self->actor;
            f32 height = actor->height;
            s128 pos = actor->body->position;
            s128 shift = func_0044BD3C(0.0f, height, 0.0f, 0.0f);
            Vec diff;
            Vec *out = &diff;
            *out = __builtin_mips5900_vsub(15, (Vec)pos, (Vec)shift, (Vec)pos);
            s128 moved = func_00174998(self, out, 100.0f);
            s128 result = (s128)__builtin_mips5900_vadd(15, (Vec)moved, (Vec)shift, (Vec)moved);
            if (self->actor->active)
                func_00276234(self->actor->body, &result);
        }
    }
    Actor *actor = self->actor;
    f32 height = actor->height;
    s128 pos = actor->body->position;
    s128 shift = func_0044BD3C(0.0f, height, 0.0f, 0.0f);
    Vec offset = __builtin_mips5900_vsub(15, (Vec)pos, (Vec)shift, (Vec)pos);
    func_00174998(self, &offset, 100.0f);
    return 0;
}
