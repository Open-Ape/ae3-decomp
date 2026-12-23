#include "common.h"
#include "m2c_ee_packed.h"

namespace {

/* Layout inferred from the timer, motion and callback accessors. */
struct Motion { u8 pad[0x30]; f32 time; };
struct Node { u8 pad[0x148]; Motion *motion; };
struct Handle { u8 pad[8]; Node *node; };
struct Parts { u8 pad[8]; void *part; };
struct Model { u8 pad[4]; Parts *parts; };
struct Actor {
    u8 pad[0xD0];
    s128 offset;
    u8 padE0[0x240 - 0xE0];
    f32 f240, f244, f248, f24C, f250, f254;
    u8 pad258[0x2E4 - 0x258];
    Model *model;
    u8 pad2E8[0x3D0 - 0x2E8];
    u8 sound[4];
    u8 pad3D4[0x414 - 0x3D4];
    s32 request;
    u8 pad418[0x464 - 0x418];
    f32 factor;
    u8 pad468[0x84C - 0x468];
    s32 active;
};
struct Handler { s32 (*callback)(); s32 adjustment; };
struct State {
    u8 pad[0x20];
    Actor *actor;
    u8 pad24[8];
    Handler next;
    u8 pad34[2];
    u8 check;
    f32 phase;
    f32 timer[4];
};
struct Globals { u8 pad[0x34]; f32 f34, f38; };

}

extern "C" {
f32 func_00331948(f32 *);
void func_003455A4(Actor *, f32, f32);
Handle *func_00344D90(Actor *);
f32 func_00344DC4(Actor *);
s32 func_0032348C();
void func_002464B0(void *, s32, f32, f32);
void func_00349B50(void *, const char *);
void func_0020C0F8(f32, f32, f32, f32);
void func_00346548(Actor *, u8, f32);
void func_0034683C(Actor *);
s32 func_00351218(State *);
extern f32 D_00635488;
extern Globals *D_00697CF4;
extern const char D_00709DE0[];
extern const Handler D_00709FC0;

s32 func_00582490(State *self)
{
    Actor *actor = self->actor;
    func_00331948(self->timer);
    f32 t = self->timer[3];
    actor->f244 = 0.0f;
    actor->f240 = 0.0f;
    f32 value = -(t * t * t) * actor->factor;
    actor->f24C = value;
    actor->f254 = value;
    actor->f250 = value;
    func_003455A4(actor, D_00697CF4->f38, D_00697CF4->f34);

    /* matching device: pack the offset directly from the four float lanes. */
    actor->offset = m2c_ee_vec4_bits(0.0f, 12.0f, 0.0f, 0.0f);
    /* Consecutive tests let several phases complete in one update. */
    if (self->phase == 0.0f) {
        Motion *motion = func_00344D90(actor)->node->motion;
        if (D_00635488 * 16.0f <= motion->time)
            self->phase += 1.0f;
    }
    if (self->phase == 1.0f && func_00344DC4(actor) >= 26.0f) {
        void *part = actor->model->parts->part;
        func_002464B0(part, func_0032348C(), 1.0f, 0.5f);
        func_00349B50(actor->sound, D_00709DE0);
        self->phase += 1.0f;
    }
    if (self->phase == 2.0f && !(func_00344DC4(actor) >= 38.0f)) {
        func_0020C0F8(0.1f, 2.0f, 0.333333f, 0.0f);
        self->phase += 1.0f;
    }
    if (self->check)
        func_00346548(actor, 1, 30.0f);
    s32 result = 0;
    if (!actor->active) {
        actor->request = 4;
        func_0034683C(actor);
        /* matching device: copy both callback words before dispatching the next state. */
        __builtin_memcpy(&self->next, &D_00709FC0, sizeof(Handler));
        result = func_00351218(self);
    }
    return result;
}
}
