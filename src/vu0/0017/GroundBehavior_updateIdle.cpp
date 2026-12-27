/* matching device: -mvu0-use-vf1-vf31 for the position update. */
#include "common.h"
#include "name_compare.h"
#include "game/enemies/GroundBehavior.h"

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
        return sameName(name.lo, n.lo) && sameName(name.hi, n.hi);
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

extern "C" {
extern const Name D_006CE710;
s32 EntityHandle_isValid(Handle *);
Source *EntityHandle_get(Handle *);
void SightSensor_update(void *, const s128 *, const s128 *, const s128 *);
s128 GroundBehavior_probeGround(GroundBehavior *, Vec *, f32);
s128 NavWalker_move(Walker *, const s128 *);
void Puppet_setPosition(Body *, s128 *);
void Puppet_update(Body *);
s128 simd_Vector_make(f32, f32, f32, f32);

/* Runs idle behavior and movement, checking sight when needed; skips ground correction during a jump and while an
 * enemy of the group spawn waits in ambush. */
s32 GroundBehavior_updateIdle(GroundBehavior *self)
{
    Name name;
    s128 direction, input, adjusted;
    Vec diff;
    s128 result;

    Step *primary = (Step *)&self->link4BC;
    Part *part = primary->action;
    part->vt->start(part, primary);
    if (!EntityHandle_isValid(&((Actor *)self->actor)->source) || !EntityHandle_get(&((Actor *)self->actor)->source)->valid()) {
        Actor *actor = (Actor *)self->actor;
        direction = actor->body->direction;
        s128 *target = &actor->target;
        SightSensor_update((u8 *)&self->sweep, &actor->position, &direction, target);
    }

    Step *last = (Step *)&self->link4E0;
    part = (Part *)self->animation;
    part->vt->update(part, (Step *)&self->animation);
    part = (Part *)self->link4D4;
    part->vt->advance(part, (Step *)&self->link4D4);
    part = last->action;
    part->vt->advance(part, last);

    Puppet_update(((Actor *)self->actor)->body);
    input = ((Actor *)self->actor)->body->position;
    adjusted = NavWalker_move(((Actor *)self->actor)->walker, &input);
    Puppet_setPosition(((Actor *)self->actor)->body, &adjusted);

    if (last->test->vt->status((Part *)self->link4E0_kind) == 1)
        return 0;
    if (primary->test->vt->status((Part *)self->link4BC_kind) == 1) {
        Header *header = ((Actor *)self->actor)->header;
        s128 lo = D_006CE710.lo;
        s128 hi = D_006CE710.hi;
        /* matching device: keep the header and both name halves live before the copy. */
        asm("" : "+r"(header), "+r"(lo), "+r"(hi));
        name.lo = lo;
        name.hi = hi;
        if (!header->different(name))
            return 0;
    }

    Actor *actor = (Actor *)self->actor;
    f32 height = actor->height;
    s128 pos = actor->body->position;
    s128 shift = simd_Vector_make(0.0f, height, 0.0f, 0.0f);
    diff = __builtin_mips5900_vsub(15, (Vec)pos, (Vec)shift, (Vec)pos);
    s128 moved = GroundBehavior_probeGround(self, &diff, 100.0f);
    result = (s128)__builtin_mips5900_vadd(15, (Vec)moved, (Vec)shift, (Vec)moved);
    if (((Actor *)self->actor)->active)
        Puppet_setPosition(((Actor *)self->actor)->body, &result);
    return 0;
}
}
