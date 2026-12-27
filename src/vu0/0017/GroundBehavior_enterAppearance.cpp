/* matching device: -mvu0-use-vf1-vf31 for the ground height and the approach distance. */
#include "common.h"
#include "game/enemies/GroundBehavior.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

/* Layouts inferred from the state selection, height adjustment and range update. */
struct Table {
    u8 pad[0x38];
    void **entries;
    s32 size;
    void *get(s32 i) const { return i < size ? entries[i] : 0; }
};
struct Body {
    u8 pad[0x10];
    void *state;
    u8 pad14[0x2C];
    s128 position;
};
struct Header { u8 pad[0x1E0]; f32 range; };
struct Actor {
    u8 pad[0x10];
    Header *header;
    Body *body;
    Table *table;
    u8 pad1C[0x50 - 0x1C];
    Vec target;
    u8 pad60[0x88 - 0x60];
    f32 height;
    u8 pad8C[4];
    bool active;
};
struct State {
    void *vt;
    Actor *actor;
    u8 data[0x20];
    s32 kind;
    void *item;
    void set(s32 i)
    {
        Actor *owner = actor;
        Table *table = owner->table;
        owner->body->state = data;
        void **out = &item;
        *out = table->get(i);
    }
};
struct Handler { const void *vt; };

extern "C" {
extern const void *GroundContinuation_LandAfterAppearance_vtable;
extern s8 D_007320F8;
extern Handler D_00732100;
s32 enemy_event_motion_Machine_dispatch(void *, s32);
s128 simd_Vector_make(f32, f32, f32, f32);
s128 GroundBehavior_probeGround(GroundBehavior *, Vec *, f32);
void GroundBehavior_jumpTo(GroundBehavior *, s128, s32, f32);
void Puppet_setPosition(Body *, s128 *);
}

static inline f32 getX(Vec v)
{
    f32 x;
    /* matching device: extract the low word without a conversion. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline f32 getY(Vec v)
{
    return getX((Vec)__builtin_mips5900_prot3w((Words)v));
}

/* Depending on the entrance type, does nothing, plays the arrival motion with optional ground correction, or starts a
 * jump to the landing point. */
extern "C" s32 GroundBehavior_enterAppearance(GroundBehavior *self)
{
    switch (self->mode) {
    case 0:
        break;
    case 1: {
        Vec diff;
        s128 result;
        u8 *animation = (u8 *)&self->animation;
        enemy_event_motion_Machine_dispatch(animation, 5);
        self->state_kind = 11;
        ((State *)&self->state_vt)->set(16);
        enemy_event_motion_Machine_dispatch(animation, 4);
        Actor *actor = (Actor *)self->actor;
        f32 height = actor->height;
        s128 pos = actor->body->position;
        s128 shift = simd_Vector_make(0.0f, height, 0.0f, 0.0f);
        diff = __builtin_mips5900_vsub(15, (Vec)pos, (Vec)shift, (Vec)pos);
        s128 moved = GroundBehavior_probeGround(self, &diff, 100.0f);
        result = (s128)__builtin_mips5900_vadd(15, (Vec)moved, (Vec)shift, (Vec)moved);
        if (((Actor *)self->actor)->active)
            Puppet_setPosition(((Actor *)self->actor)->body, &result);
        break;
    }
    case 2: {
        if (!D_007320F8) {
            D_007320F8 = 1;
            D_00732100.vt = &GroundContinuation_LandAfterAppearance_vtable;
        }
        u8 *animation = (u8 *)&self->animation;
        Actor *actor = (Actor *)self->actor;
        s128 shift = simd_Vector_make(0.0f, actor->height, 0.0f, 0.0f);
        Vec diff;
        Vec *out = &diff;
        *out = __builtin_mips5900_vsub(15, actor->target, (Vec)shift, actor->target);
        s128 moved = GroundBehavior_probeGround(self, out, 100.0f);
        s128 point = (s128)__builtin_mips5900_vadd(15, (Vec)moved, (Vec)shift, (Vec)moved);
        self->unknown_44C = &D_00732100;
        self->blend = 0;
        enemy_event_motion_Machine_dispatch(animation, 5);
        self->state_kind = 11;
        State *state = (State *)&self->state_vt;
        ((State *)&self->state_vt)->set(19);
        if (!state->item)
            ((State *)&self->state_vt)->set(2);
        Actor *now = (Actor *)self->actor;
        Vec delta = __builtin_mips5900_vsub(15, (Vec)point, (Vec)now->body->position, (Vec)point);
        GroundBehavior_jumpTo(self, point, 1, __builtin_fabsf(getY(delta)) + now->header->range);
        enemy_event_motion_Machine_dispatch(animation, 4);
        break;
    }
    }
    return 0;
}
