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
extern f32 D_00635488;
extern u8 D_00698E48[];
s128 func_00235940(void *, s128);
s32 func_0036F508(void *, s32, s32);
s32 func_00189A2C(void *, s32);
void func_001A2B90(Actor *);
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
extern "C" s32 func_001A3A18(Actor *self, void *task)
{
    s128 target = func_00235940(self->tracker, self->model->position);
    self->target = target;
    f32 distance = length(withY(sub((Vec)target, (Vec)self->model->position), 0.0f));
    if (distance < 40.0f) {
        self->idle = false;
        self->farTime = 0.0f;
        self->nearTime += D_00635488;
        self->speed = 60.0f;
    } else if (distance > 80.0f) {
        self->idle = false;
        self->speed = 0.0f;
        self->farTime += D_00635488;
        if (self->farTime > 3.0f)
            func_00189A2C(task, 5);
        self->nearTime = 0.0f;
    } else {
        self->idle = true;
        self->farTime = 0.0f;
        self->nearTime += D_00635488;
    }
    if (self->nearTime > 1.0f) {
        if (func_0036F508(D_00698E48, 0, 3) == 1)
            func_00189A2C(task, 6);
        self->nearTime = 0.0f;
    }
    func_001A2B90(self);
    return 0;
}
