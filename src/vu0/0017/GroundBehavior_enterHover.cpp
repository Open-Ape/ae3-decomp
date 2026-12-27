/* matching device: -mvu0-use-vf1-vf31 for the ground height. */
#include "common.h"
#include "game/enemies/GroundBehavior.h"

typedef float Vec __attribute__((vector_size(16)));

/* Layouts inferred from the state selection and height adjustment. */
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
struct Actor {
    u8 pad[0x10];
    void *header;
    Body *body;
    Table *table;
    u8 pad1C[0x88 - 0x1C];
    f32 height;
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

extern "C" {
s32 enemy_event_motion_Machine_dispatch(void *, s32);
s128 simd_Vector_make(f32, f32, f32, f32);
s128 GroundBehavior_probeGround(GroundBehavior *, Vec *, f32);
f32 simd_getY(Vec);
}

/* When hovering begins, adjusts the height offset if the ground probe succeeds and requests the idle motion. */
extern "C" s32 GroundBehavior_enterHover(GroundBehavior *self)
{
    u8 *animation = (u8 *)&self->animation;
    Actor *actor = (Actor *)self->actor;
    s128 pos = actor->body->position;
    s128 shift = simd_Vector_make(0.0f, actor->height, 0.0f, 0.0f);
    Vec diff = __builtin_mips5900_vsub(15, (Vec)pos, (Vec)shift, (Vec)pos);
    s128 moved = GroundBehavior_probeGround(self, &diff, 100.0f);
    Vec result = __builtin_mips5900_vadd(15, (Vec)moved, (Vec)shift, (Vec)moved);
    Vec delta = __builtin_mips5900_vsub(15, (Vec)pos, result, (Vec)pos);
    actor->height += simd_getY(delta);
    enemy_event_motion_Machine_dispatch(animation, 5);
    self->state_kind = 0;
    ((State *)&self->state_vt)->set(2);
    enemy_event_motion_Machine_dispatch(animation, 4);
    return 0;
}
