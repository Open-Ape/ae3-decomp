#include "common.h"

/* Layouts inferred from the calls and field accesses. Field names are guesses. */
struct Actor {
    u8 pad[0x20];
    u128 position;
    u8 pad30[0x5C - 0x30];
    f32 heading;
    u8 pad60[0x200 - 0x60];
    f32 f200, f204;
    u8 pad208[8];
    u128 v210, v220, v230;
    f32 f240, f244, f248, f24C, f250, f254;
    u8 pad258[0x310 - 0x258];
    u128 v310;
    u8 pad320[0x477 - 0x320];
    u8 f477;
};
struct Vehicle {
    u8 pad[0x60];
    f32 life;
};
struct Action;
typedef void (Action::*Step)();
struct Action {
    u8 pad[0x20];
    Actor *actor;
    u8 pad24[8];
    Step next;
    Vehicle *vehicle;
    u8 pad38[4];
    f32 timer;
};
struct Shaker;
struct State;

extern "C" {
extern const Step D_00713488;
extern f32 D_00635488;
extern Shaker *D_006A331C;
u128 func_0047DACC(u128, f32);
/* matching device: the definition takes a float vector; here the zero vector is passed as an integer. */
f32 func_0044C3A8(u128);
u128 func_0044C3C8(u128, f32);
s32 func_003439A0(Actor *, s32);
void func_003A5C34(Vehicle *, bool);
void func_00168838(f32, f32);
s32 func_00351218(Action *);
void func_002B8354(Shaker *, f32, f32);
s32 func_0033E6B8(Actor *);
State *func_0033E804(Actor *, int, f32, f32);
}

/* Clears the motion of the actor. */
static inline void stop(Actor *actor)
{
    f32 zero = 0.0f;
    u128 reset = func_0047DACC(0, zero);
    actor->v210 = reset;
    actor->v230 = reset;
    actor->v220 = reset;
    actor->f204 = zero;
    actor->f200 = zero;
    f32 height = func_0044C3A8(0);
    actor->f24C = height;
    actor->f254 = height;
    actor->f250 = height;
    actor->f244 = zero;
    actor->f240 = zero;
}

/* Waits until the vehicle is lost or the actor may leave it. */
static inline s32 ride(Action *self)
{
    Actor *actor = self->actor;
    /* matching device: keep the running time in f1, so that the sum is made in that register. */
    register f32 time asm("$f1") = self->timer;
    time += D_00635488;
    self->timer = time;
    func_002B8354(D_006A331C, 0.5f, 0.08f);
    if (self->vehicle->life <= 0.0f || (0.5f < self->timer && func_0033E6B8(actor))) {
        f32 heading = actor->heading;
        actor->v310 = func_0044C3C8(func_0047DACC(actor->position, heading), 1.0f);
        return (s32)func_0033E804(actor, 2, 1.0f, 0.0f);
    }
    return 0;
}

extern "C" s32 func_005B279C(Action *self)
{
    Actor *actor = self->actor;
    s32 result;
    stop(actor);
    actor->f477 = 0;
    if (0.1f < self->timer && func_003439A0(actor, 0x1A)) {
        func_003A5C34(self->vehicle, false);
        actor->f477 = 1;
        self->next = D_00713488;
        func_00168838(0.3f, 0.6f);
        result = func_00351218(self);
    } else {
        result = ride(self);
    }
    return result;
}
