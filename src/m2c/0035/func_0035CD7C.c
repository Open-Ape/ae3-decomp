#include "common.h"

typedef struct {
    u8 pad[4];
    void *queue;
    _Bool start, stop, pause, resume;
    s32 id;
    u8 gap[8];
    f32 last, elapsed;
} State;

typedef struct {
    u8 pad[0x14];
    State *state;
} Owner;

s32 *func_001F273C(void *);
s32 func_001F243C(s32 *);
void func_001F23F0(void *, s32);
void func_0035CCF0(Owner *);
f32 func_0035F510(void);
s32 func_00401120(s32);
s32 func_004012E0(s32);
s32 func_004013B0(s32, s32);
s32 func_00401438(s32);

void func_0035CD7C(Owner *p) {
    f32 now;
    switch ((u32)func_001F243C(func_001F273C(&p->state->queue))) {
    case 2:
        p->state->resume = 0;
        p->state->pause = 0;
        p->state->stop = 0;
        p->state->last = func_0035F510();
        p->state->elapsed = 0.0f;
        if (p->state->start) {
            p->state->start = 0;
            func_00401120(p->state->id);
            func_0035CCF0(p);
            func_001F23F0(func_001F273C(&p->state->queue), 3);
        }
        break;
    case 3:
        now = func_0035F510();
        p->state->elapsed += now - p->state->last;
        p->state->last = now;
        func_0035CCF0(p);
        if (p->state->stop) {
            p->state->stop = 0;
            func_004012E0(p->state->id);
            func_001F23F0(func_001F273C(&p->state->queue), 2);
        } else if (p->state->pause) {
            p->state->pause = 0;
            func_004013B0(p->state->id, 3);
            func_001F23F0(func_001F273C(&p->state->queue), 4);
        }
        break;
    case 4:
        p->state->last = func_0035F510();
        if (p->state->resume) {
            func_00401438(p->state->id);
            p->state->resume = 0;
            func_001F23F0(func_001F273C(&p->state->queue), 3);
            /* matching device: retain the resume call before the epilogue */
            __asm__ volatile("");
        }
        break;
    }
}
