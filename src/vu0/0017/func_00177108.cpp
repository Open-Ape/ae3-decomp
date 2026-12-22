/* matching device: -mvu0-use-vf1-vf31 for the ground height and the approach distance. */
#include "common.h"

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
struct Self {
    u8 pad[8];
    Actor *actor;
    u8 pad0C[0x3B0 - 0xC];
    State state;
    u8 pad3E0[0x43C - 0x3E0];
    s32 blend;
    u8 pad440[0x44C - 0x440];
    Handler *handler;
    u8 pad450[0x4B0 - 0x450];
    u8 animation[0x690 - 0x4B0];
    s32 mode;
};

extern "C" {
extern const void *D_006A6748;
extern s8 D_007320F8;
extern Handler D_00732100;
s32 func_004A0F80(void *, s32);
s128 func_0044BD3C(f32, f32, f32, f32);
s128 func_00174998(Self *, Vec *, f32);
void func_00177DBC(Self *, s128, s32, f32);
void func_00276234(Body *, s128 *);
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

extern "C" s32 func_00177108(Self *self)
{
    switch (self->mode) {
    case 0:
        break;
    case 1: {
        Vec diff;
        s128 result;
        u8 *animation = self->animation;
        func_004A0F80(animation, 5);
        self->state.kind = 11;
        self->state.set(16);
        func_004A0F80(animation, 4);
        Actor *actor = self->actor;
        f32 height = actor->height;
        s128 pos = actor->body->position;
        s128 shift = func_0044BD3C(0.0f, height, 0.0f, 0.0f);
        diff = __builtin_mips5900_vsub(15, (Vec)pos, (Vec)shift, (Vec)pos);
        s128 moved = func_00174998(self, &diff, 100.0f);
        result = (s128)__builtin_mips5900_vadd(15, (Vec)moved, (Vec)shift, (Vec)moved);
        if (self->actor->active)
            func_00276234(self->actor->body, &result);
        break;
    }
    case 2: {
        if (!D_007320F8) {
            D_007320F8 = 1;
            D_00732100.vt = &D_006A6748;
        }
        u8 *animation = self->animation;
        Actor *actor = self->actor;
        s128 shift = func_0044BD3C(0.0f, actor->height, 0.0f, 0.0f);
        Vec diff;
        Vec *out = &diff;
        *out = __builtin_mips5900_vsub(15, actor->target, (Vec)shift, actor->target);
        s128 moved = func_00174998(self, out, 100.0f);
        s128 point = (s128)__builtin_mips5900_vadd(15, (Vec)moved, (Vec)shift, (Vec)moved);
        self->handler = &D_00732100;
        self->blend = 0;
        func_004A0F80(animation, 5);
        self->state.kind = 11;
        State *state = &self->state;
        self->state.set(19);
        if (!state->item)
            self->state.set(2);
        Actor *now = self->actor;
        Vec delta = __builtin_mips5900_vsub(15, (Vec)point, (Vec)now->body->position, (Vec)point);
        func_00177DBC(self, point, 1, __builtin_fabsf(getY(delta)) + now->header->range);
        func_004A0F80(animation, 4);
        break;
    }
    }
    return 0;
}
