/* matching device: -fforce-addr keeps the constant and slot addresses in registers. */
#include "common.h"

/* Times, limits and slot counts are inferred from the display updates. */
typedef struct {
    u8 pad0[8];
    f32 value, limit;
    u8 pad10[4];
    u8 slots;
} Counter;

typedef struct { u8 pad0[8]; f32 length; } Motion;
typedef struct { Motion *motion; } Model;
typedef struct { u8 pad0[12]; s32 active; } Mode;

typedef struct {
    u8 pad0[0x58];
    Model *model;
    f32 duration;
    u8 pad60[0x18];
    s32 node78, node7C, node80, node84;
    u8 pad88[8];
    s32 node90;
    u8 pad94[4];
    f32 elapsed;
    s32 nodes9C[13];
    u8 padD0[8];
    u8 hidden, reversed;
    s32 nodeDC;
    f32 delay;
    u8 padE4[8];
    s32 nodesEC[10], nodes114[10], nodes13C[10], nodes164[10];
    u8 pad18C[0xB8];
    s32 filled;
    f32 time;
    u8 pad24C[0x3C];
    f32 frame;
} Display;

extern Mode D_00649910;
s32 func_002366F0(void);
s32 func_00236780(void);
Counter *func_0029157C(void);
void func_0038D9CC(Model *, s32);
void func_0038DAC8(Model *, s32, s32);
void func_0038E17C(Model *, s32, s32);

static inline void draw_slots(Display *d, Counter *c)
{
    s32 i;
    for (i = 0; i < 10; ++i) {
        if (i < c->slots) {
            if (i >= d->filled)
                func_0038DAC8(d->model, d->nodes164[i], 12);
        } else {
            func_0038DAC8(d->model, d->nodesEC[i], 12);
            func_0038DAC8(d->model, d->nodes114[i], 12);
            func_0038DAC8(d->model, d->nodes13C[i], 12);
            func_0038DAC8(d->model, d->nodes164[i], 12);
        }
    }
}

void func_002AB7F4(Display *d)
{
    if (func_002366F0() && !func_00236780())
        return;

    Counter *c = func_0029157C();
    Mode *mode = &D_00649910;
    func_0038D9CC(d->model, 8);
    func_0038DAC8(d->model, d->node7C, 12);
    func_0038DAC8(d->model, d->nodes9C[12], 12);

    if (!mode->active) {
        if (d->time >= 1.0f) {
            func_0038E17C(d->model, d->node84, 0);
            d->hidden = 0;
        } else if (!d->hidden) {
            func_0038DAC8(d->model, d->node84, 12);
        } else {
            func_0038E17C(d->model, d->node84, 4);
        }
    } else if (c->value <= c->limit) {
        func_0038E17C(d->model, d->node84, 0);
    } else {
        if (!d->hidden)
            func_0038DAC8(d->model, d->node84, 12);
        func_0038E17C(d->model, d->node84, 4);
    }

    f32 frame = d->frame;
    s32 started = frame > 0.0f;
    s32 running = frame < d->model->motion->length - 1.0f;
    if (started & running)
        func_0038DAC8(d->model, d->node84, 12);

    if (!mode->active) {
        func_0038DAC8(d->model, d->node80, 12);
        if (d->delay <= 0.0f)
            func_0038DAC8(d->model, d->nodeDC, 12);
    } else {
        func_0038DAC8(d->model, d->node78, 12);
    }

    if (mode->active) {
        f32 last = d->model->motion->length - 1.0f;
        if (!(last <= d->frame)) {
            if (d->frame >= last * 0.5f)
                d->reversed = 0;
            func_0038DAC8(d->model, d->node90, 12);
        }
    } else if (!(d->frame <= 0.0f)) {
        if (d->frame <= (d->model->motion->length - 1.0f) * 0.5f)
            d->reversed = 1;
        func_0038DAC8(d->model, d->node90, 12);
    }

    if (mode->active && c->value <= c->limit
        && !(d->elapsed <= d->duration * 0.15f) && !(d->duration * 0.85f <= d->elapsed)) {
        func_0038DAC8(d->model, d->nodes9C[0], 12);
        func_0038DAC8(d->model, d->nodes9C[1], 12);
        func_0038DAC8(d->model, d->nodes9C[2], 12);
        func_0038DAC8(d->model, d->nodes9C[3], 12);
        func_0038DAC8(d->model, d->nodes9C[4], 12);
        func_0038DAC8(d->model, d->nodes9C[5], 12);
        func_0038DAC8(d->model, d->nodes9C[6], 12);
        func_0038DAC8(d->model, d->nodes9C[7], 12);
        func_0038DAC8(d->model, d->nodes9C[8], 12);
        func_0038DAC8(d->model, d->nodes9C[9], 12);
        func_0038DAC8(d->model, d->nodes9C[10], 12);
        func_0038DAC8(d->model, d->nodes9C[11], 12);
        func_0038DAC8(d->model, d->nodes9C[12], 12);
    }
    draw_slots(d, c);
}
