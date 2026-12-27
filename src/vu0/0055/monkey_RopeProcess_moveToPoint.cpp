#include "common.h"

/* Layout shared with monkey_RopeProcess_construct, monkey_RopeProcess_mountRope and monkey_RopeProcess_turn. */
typedef float Vec __attribute__((vector_size(16)));
struct State { s32 first, second; };
struct Node { u8 pad[0x20]; Vec pos; u8 pad30[0x20]; Node **next; };
struct Body { u8 pad[0x40]; Vec pos; };
struct Actor { u8 pad[0x14]; Body *body; };
struct Action {
    void *vt;
    Actor *actor;
    State state;
    s32 f10, f14;
    bool waiting;
    s32 slot;
    s32 f20, f24;
    Node *node;
    bool done;
    u8 pad2D[0x13];
    Vec from;
    Vec to;
    f32 duration;
    f32 time;
};

extern f32 game_pictureTime;
extern "C" {
extern u8 playerStatus[];
extern const State monkey_RopeProcess_Step_Turn, D_00705378;
f32 Vector_dot(Vec, Vec);
void Puppet_setPosition(Body *, Vec *);
s32 monkeyProcess_update(Action *, s32);
s32 monkey_RopeProcess_moveToPoint(Action *self, s32 arg);
}

static inline bool closed(s32 slot) { return playerStatus[slot + 0xCC] ^ 1; }
static inline f32 length(Vec v) { return __builtin_sqrtf(Vector_dot(v, v)); }
static inline Vec lerp(Vec a, Vec b, f32 t)
{
    Vec x = __builtin_mips5900_vmulf(15, a, 1.0f - t, a);
    Vec y = __builtin_mips5900_vmulf(15, b, t, b);
    return __builtin_mips5900_vadd(15, x, y, x);
}

/* Moves the monkey along the rope to the next point at 6 units per second, or lets it fall if it was hit or its
 * partner was caught. */
s32 monkey_RopeProcess_moveToPoint(Action *self, s32 arg)
{
    State copy, next;
    Body *body = self->actor->body;
    /* The two paths exchange the source and copy slots of the state on the stack. */
    if (self->done || (self->waiting && !closed(self->slot))) {
        copy = D_00705378;
        self->state = copy;
        next = copy;
        return monkeyProcess_update(self, arg);
    }
    if (self->time == 0.0f) {
        self->from = body->pos;
        self->to = self->node->pos;
        self->duration = length(__builtin_mips5900_vsub(15, self->from, self->to, self->from)) * 0.16666666f;
    }
    self->time += game_pictureTime;
    if (self->time < self->duration) {
        Vec pos = lerp(self->from, self->to, self->time / self->duration);
        Puppet_setPosition(body, &pos);
        return 0;
    }
    Puppet_setPosition(body, &self->to);
    self->time = 0.0f;
    self->node = *self->node->next;
    next = monkey_RopeProcess_Step_Turn;
    self->state = next;
    copy = next;
    return monkeyProcess_update(self, arg);
}
