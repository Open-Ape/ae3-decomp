/* matching device: -mvu0-use-vf1-vf31 for the ground height. */
#include "common.h"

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
struct Self {
    u8 pad[8];
    Actor *actor;
    u8 pad0C[0x3B0 - 0xC];
    State state;
    u8 pad3E0[0x4B0 - 0x3E0];
    u8 animation[12];
};

extern "C" {
s32 func_004A0F80(void *, s32);
s128 func_0044BD3C(f32, f32, f32, f32);
s128 func_00174998(Self *, Vec *, f32);
f32 func_0044C3A8(Vec);
}

extern "C" s32 func_0017743C(Self *self)
{
    u8 *animation = self->animation;
    Actor *actor = self->actor;
    s128 pos = actor->body->position;
    s128 shift = func_0044BD3C(0.0f, actor->height, 0.0f, 0.0f);
    Vec diff = __builtin_mips5900_vsub(15, (Vec)pos, (Vec)shift, (Vec)pos);
    s128 moved = func_00174998(self, &diff, 100.0f);
    Vec result = __builtin_mips5900_vadd(15, (Vec)moved, (Vec)shift, (Vec)moved);
    Vec delta = __builtin_mips5900_vsub(15, (Vec)pos, result, (Vec)pos);
    actor->height += func_0044C3A8(delta);
    func_004A0F80(animation, 5);
    self->state.kind = 0;
    self->state.set(2);
    func_004A0F80(animation, 4);
    return 0;
}
