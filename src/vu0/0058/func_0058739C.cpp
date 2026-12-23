#include "common.h"
#include "m2c_ee_packed.h"

namespace {
/* Layout inferred from the shot states of this actor and the effect calls. */
typedef float Vec __attribute__((vector_size(16)));
struct Actor {
    u8 pad[0x240];
    f32 dx, dy, pad248, height, height1, height2;
};
struct State { s32 (*handler)(); s32 adjustment; };
struct Action {
    u8 pad[0x20];
    Actor *actor;
    u8 gap[12];
    State next;
    s32 frames;
    u8 pad3C[0x50 - 0x3C];
    s128 position;
    Vec direction;
};
struct Name { s128 key[2]; };
struct Clip { Name name; s128 params; };
struct Part { u8 pad[0x40]; s32 enabled; };
struct Node { u8 pad[0x140]; Part *part; };
struct Handle { u16 id, generation; };
struct Effect { s32 duration, frame; s128 *position; };
}

extern "C" {
extern const State D_0070ABE8;
extern const char D_0070ABA0[], D_0070ABF0[], D_0070AC00[], D_0070AC10[], D_0070AC28[];
extern f32 D_00635484;
s32 func_00343800(Actor *);
s32 func_00350FA8(Clip *, const char *);
Node *func_00344DA0(Actor *);
Node *func_0031AF8C(Node *, Clip *, s32, f32);
Name Octaword_fromText(const char *);
void *func_00165494(void *, s128 *, s128, s128, Vec);
Effect *func_0016533C(Handle *);
void func_00168AD8(f32, f32);
s32 func_00351218(Action *);

s32 func_0058739C(Action *self)
{
    Actor *actor = self->actor;
    Clip aim, shoot, jump, fall;
    if (!func_00343800(actor)) {
        func_00350FA8(&aim, D_0070ABF0);
        func_00350FA8(&shoot, D_0070AC00);
        Node *node = func_0031AF8C(func_00344DA0(actor), &aim, 0, 1.0f);
        node->part->enabled = 1;
        func_0031AF8C(node, &shoot, 0, 1.0f)->part->enabled = 1;
        self->frames = (s32)(D_00635484 * 0.22f);
    } else {
        func_00350FA8(&jump, D_0070AC28);
        func_00350FA8(&fall, D_0070ABA0);
        Node *node = func_0031AF8C(func_00344DA0(actor), &jump, 0, 1.0f);
        node->part->enabled = 1;
        func_0031AF8C(node, &fall, 10, 1.0f);
        actor->height1 = actor->height2 = actor->height = 60.0f;
        actor->dy = 0.0f;
        actor->dx = 0.0f;
        self->frames = (s32)(D_00635484 * 0.2f);
    }

    Handle handle;
    Name name = Octaword_fromText(D_0070AC10);
    func_00165494(&handle, name.key, 0, m2c_ee_vec4_bits(1.0f, 1.0f, 1.0f, 0.0f), self->direction);
    Effect *effect = func_0016533C(&handle);
    effect->duration = 10;
    effect->frame = 0;
    func_0016533C(&handle)->position = &self->position;
    func_00168AD8(0.4f, 0.2f);

    s32 (*handler)() = D_0070ABE8.handler;
    s32 adjustment = D_0070ABE8.adjustment;
    self->next.handler = handler;
    self->next.adjustment = adjustment;
    return func_00351218(self);
}
}
