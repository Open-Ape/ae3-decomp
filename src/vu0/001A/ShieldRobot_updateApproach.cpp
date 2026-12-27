/* matching device: -mvu0-use-vf1-vf31 enables VU0 register allocation. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

/* Layouts inferred from the target copy and the three distance timers. */
struct Model { u8 pad[0x40]; s128 position; };
struct Actor {
    u8 pad[0x10];
    Model *model;
    u8 pad14[0x44A - 0x14];
    bool idle;
    u8 pad44B[0x68C - 0x44B];
    void *tracker;
    u8 pad690[0x10];
    s128 target;
    u8 pad6B0[8];
    f32 farTime, nearTime;
    u8 pad6C0[0xC];
    f32 speed;
};

extern "C" {
extern f32 game_pictureTime;
extern u8 gameRandom[];
s128 entity_getNearestTargetPoint(void *, s128);
s32 Random_int(void *, s32, s32);
s32 zak_shi_Machine_dispatch(void *, s32);
void ShieldRobot_updateTargetAngle(Actor *);
}

static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }

/* Replaces the Y lane while keeping X, Z and W. */
static inline Vec withY(Vec v, f32 y)
{
    Pair xy;
    /* matching device: insert Y in the low pair in a general register. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    Pair zw = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (Vec)__builtin_mips5900_pcpyld(zw, xy);
}

static inline f32 length(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 squared;
    /* matching device: extract the low word before the transfer to the FPU. */
    asm("sll %0,%1,0" : "=r"(squared) : "r"(d));
    return __builtin_sqrtf(squared);
}

/* Tracks how long the target stays near or far and picks the next step. */
extern "C" s32 ShieldRobot_updateApproach(Actor *self, void *task)
{
    s128 target = entity_getNearestTargetPoint(self->tracker, self->model->position);
    self->target = target;
    f32 distance = length(withY(sub((Vec)target, (Vec)self->model->position), 0.0f));
    if (distance < 40.0f) {
        self->idle = false;
        self->farTime = 0.0f;
        self->nearTime += game_pictureTime;
        self->speed = 60.0f;
    } else if (distance > 80.0f) {
        self->idle = false;
        self->speed = 0.0f;
        self->farTime += game_pictureTime;
        if (self->farTime > 3.0f)
            zak_shi_Machine_dispatch(task, 5);
        self->nearTime = 0.0f;
    } else {
        self->idle = true;
        self->farTime = 0.0f;
        self->nearTime += game_pictureTime;
    }
    if (self->nearTime > 1.0f) {
        if (Random_int(gameRandom, 0, 3) == 1)
            zak_shi_Machine_dispatch(task, 6);
        self->nearTime = 0.0f;
    }
    ShieldRobot_updateTargetAngle(self);
    return 0;
}
