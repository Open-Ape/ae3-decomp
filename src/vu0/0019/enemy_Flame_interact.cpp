/* matching device: -mvu0-use-vf1-vf31 keeps the direction calculation in the VU. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));

/* Inferred from the argument to the actor's seventh virtual function. */
struct Message {
    s128 direction, zero;
    f32 strength;
    s128 key;
    s64 serial;
};
struct Actor {
    s32 (**vt)(Actor *, void *, s32, Message *);
    u8 pad[0x2C];
    Vec position;
};
struct Model {
    u8 pad[12];
    void *owner;
    u8 pad10[0x30];
    Vec position;
};
extern "C" s64 D_006A2F28;

struct Source {
    Model *model;
    s32 index;
    u8 active;
};
struct Entry { Actor *actor; s32 value; };
struct Results { Entry *items; s32 count; u8 pad[8]; };
struct Transform { Vec rows[4]; };
extern "C" {
extern s128 D_006D24D0;
void Puppet_markMatrix(Transform *, Model *, s32);
void FoundObjects_constructInCapsule(Results *, Vec, Vec, f32, void *, s32);
void EntityHitList_destruct(Results *);
}

/* While active, sends a strength-10 enemy_flame hit to each object in a radius-3 capsule extending 18 times the mark's
 * negative X axis. */
extern "C" void enemy_Flame_interact(Source *self)
{
    if (!self->model || !self->active)
        return;

    Transform m;
    Results hits;
    Puppet_markMatrix(&m, self->model, self->index);
    Vec start = m.rows[3];
    Vec size = __builtin_mips5900_vmulf(15, m.rows[0], 18.0f, m.rows[0]);
    Vec end = __builtin_mips5900_vsub(15, start, size, start);
    FoundObjects_constructInCapsule(&hits, start, end, 3.0f, self->model->owner, 4);

    Message msg;
    /* matching device: retain the serial through the key and strength stores. */
    Message *out = &msg;
    msg.direction = 0;
    msg.zero = 0;
    s64 serial = D_006A2F28++;
    msg.key = D_006D24D0;
    msg.strength = 10.0f;
    out->serial = serial;

    for (s32 i = 0; i < hits.count; ++i) {
        Actor *actor = hits.items[i].actor;
        Model *model = self->model;
        msg.direction = (s128)__builtin_mips5900_vsub(15, actor->position, model->position, actor->position);
        actor->vt[6](actor, model->owner, 0, &msg);
    }
    EntityHitList_destruct(&hits);
}
