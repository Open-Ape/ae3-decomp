#include "common.h"

/* Field names inferred from the animation accessors and the three-word request. */
typedef int Words __attribute__((vector_size(16)));
struct Request { s32 id; f32 time; s32 mode; };
struct Model { u8 pad[0x28]; f32 weight; };
struct Actor {
    u8 pad[4];
    Model *model;
    u8 pad08[0x10 - 8];
    u8 transform[0xD0 - 0x10];
    Words offset;
    u8 padE0[0x200 - 0xE0];
    f32 x, y;
    s128 v210, v220, v230;
    f32 f240, f244, f248, f24C, f250, f254;
    u8 pad258[0x3D0 - 0x258];
    u8 sound[4];
};
struct State {
    u8 pad[0x20];
    Actor *actor;
    u8 pad24[0x10];
    u8 active, started;
};
struct Motion { u8 pad[0x30]; f32 time; };
struct Node { u8 pad[0x148]; Motion *motion; };
struct Handle { u8 pad[8]; Node *node; };

extern "C" {
Handle *func_00344D90(Actor *);
void func_003499BC(void *, s32);
f32 func_00344DEC(Actor *);
f32 func_00344DC4(Actor *);
void func_00356708(void *, f32, f32);
/* matching device: the result is kept as s32; the definition returns a pointer and takes the request by reference. */
s32 func_0033F41C(Actor *, Request *);

static inline Words Vec4(f32 x, f32 y, f32 z, f32 w)
{
    Words xy, zw;
    /* matching device: pack the word lanes on the EE. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: pack the word lanes on the EE. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

s32 func_00582950(State *self)
{
    Actor *actor = self->actor;
    s128 clear = 0;
    actor->y = 0.0f;
    actor->v210 = clear;
    /* matching device: reload the cleared field for all five stores and the packed offset. */
    f32 y = *(volatile f32 *)&actor->y;
    actor->x = 0.0f;
    actor->offset = Vec4(y, y, y, y);
    actor->v230 = clear;
    actor->v220 = clear;
    actor->f254 = y;
    actor->f250 = y;
    actor->f244 = y;
    actor->f240 = y;
    actor->f24C = y;

    f32 time = func_00344D90(actor)->node->motion->time;
    if (!self->active && time > 0.6f) {
        self->active = 1;
        func_003499BC(actor->sound, 0);
    }
    f32 frame = (func_00344DEC(actor) - 20.0f) >? 24.0f;
    u8 started = self->started;
    /* matching device: finish the maximum before branching on the flag. */
    asm("" : "+f"(frame) : "r"(started));
    if (!started && frame <= func_00344DC4(actor)) {
        self->started = 1;
        f32 angle = 3.1415923f;
        f32 speed = 10.471973f;
        func_00356708(actor->transform, speed, angle);
    }

    Request request;
    request.id = 61;
    request.time = 14.0f;
    request.mode = 10;
    s32 result = func_0033F41C(actor, &request);
    if (result) {
        if (self->active)
            func_003499BC(actor->sound, 1);
        else
            actor->model->weight = 0.2f;
        return result;
    }
    return 0;
}
}
