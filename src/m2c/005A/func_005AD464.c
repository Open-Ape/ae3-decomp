#include "common.h"

/* Next state: a function and an adjustment, as stored at D_00710F20. */
typedef struct {
    void *fn;
    s32 delta;
} Handler;

typedef struct {
    u8 pad0[0x200];
    f32 f200;
    f32 f204;
    u8 pad208[8];
    s128 v210;
    s128 v220;
    s128 v230;
    f32 f240;
    f32 f244;
    u8 pad248[4];
    f32 f24C;
    f32 f250;
    f32 f254;
    u8 pad258[0x840 - 0x258];
    s32 pose;
} Body;

typedef struct {
    u8 pad0[0x20];
    Body *body;
    u8 pad24[0x2C - 0x24];
    Handler next;
    u8 pad34[0x40 - 0x34];
    s32 count;
    u8 pad44[4];
    s32 timer;
} Self;

/* A bone name as built by func_00350FA8. */
typedef struct {
    u8 data[0x30];
} Name;

s128 func_0047DACC(s128, f32);
f32 func_0044C3A8(s128);
void func_00350FA8(Name *, const char *);
void *func_00344DA0(Body *);
void *func_0031AF8C(void *, Name *, s32, f32);
s32 func_00351218(Self *);
extern f32 D_00635484;
extern const Handler D_00710F20;

/* State entry: resets the body vectors, restarts the counters and plays the climb stand motion, then hands
 * over to the next state. */
s32 func_005AD464(Self *self)
{
    Body *body = self->body;
    f32 zero = 0.0f;
    Name name;
    f32 r;

    body->pose = 0x12;
    body->v220 = body->v230 = body->v210 = func_0047DACC(0, zero);
    body->f200 = body->f204 = zero;
    r = func_0044C3A8(0);
    body->f250 = body->f254 = body->f24C = r;
    self->count = 0;
    body->f240 = body->f244 = zero;
    self->timer = D_00635484 * 6.49999857f * 0.016666666f;
    func_00350FA8(&name, "clm_s_std");
    func_0031AF8C(func_00344DA0(body), &name, 6, 0.5f);
    self->next = D_00710F20;
    return func_00351218(self);
}
