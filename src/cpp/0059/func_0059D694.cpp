#include "common.h"

/* Layout inferred from the list access and the scale write through the actor handle. */
struct Value {
    u8 pad[0x34];
    f32 scale;
};
struct Node {
    u8 pad[0x148];
    Value *value;
};
struct Handle {
    u8 pad[8];
    Node *node;
};
struct List {
    u8 pad[4];
    void **data;
    s32 count;
    u8 padC[0x10];
    s32 index;
};
struct Actor {
    u8 pad[0x40C];
    List *list;
};
struct Self {
    u8 pad[0x20];
    Actor *actor;
    u8 pad24[0x54];
    f32 scale;
    u8 pad7C[0x150];
    s32 frames;
    s8 reduced, pad1D1[2], active;
};

extern "C" {
Handle *func_00344D90(Actor *);
void func_0034F2A0(Self *);
void func_00350264(Actor *);
void *func_00352868(void *);
s32 func_00352D2C(List *, void *);
void func_0059E8D0(Self *, s32);

/* matching device: inline both scale updates along their separate return paths. */
static inline void setScale(Self *self, Actor *actor)
{
    f32 factor = self->reduced ? 0.75f : 1.0f;
    func_00344D90(actor)->node->value->scale = self->scale * factor;
}

s32 func_0059D694(Self *self)
{
    Actor *actor = self->actor;
    /* matching device: return each path's state through t6. */
    register s32 state asm("t6") = 6;
    __asm__("" : "+r"(state));
    if (self->active) {
        void *item;
        /* matching device: retain the list in s1 across the lookup calls. */
        register List *list asm("s1");
        if (--self->frames == 0 && (list = actor->list, item = list->data[list->index])) {
            func_00350264(actor);
            s32 next = func_00352D2C(list, func_00352868(item));
            if (next >= 0) {
                list->index = next;
                state = 3;
            } else if (list->count > 0) {
                list->index = 0;
                state = 3;
            } else {
                setScale(self, actor);
                state = 6;
            }
        } else {
            if (self->frames < 0) {
                func_0059E8D0(self, 0);
                setScale(self, actor);
            }
            func_0034F2A0(self);
            state = 0;
        }
    }
    /* matching device: join the state choices before the epilogue. */
    __asm__("" : "+r"(state));
    return state;
}
}
