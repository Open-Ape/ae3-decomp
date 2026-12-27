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

s32 *StateStack_current(void *);
s32 State_step(s32 *);
void State_set(void *, s32);
void BgmTask_applyVolume(Owner *);
f32 soundThread_getSeconds(void);
s32 Sg2Sequence_play(s32);
s32 Sg2Sequence_stop(s32);
s32 Sg2Sequence_pause(s32, s32);
s32 Sg2Sequence_resume(s32);

/* Carries out the orders to start, stop, pause and resume the music, counts its time and keeps its volume up to date. */
void BgmTask_update(Owner *p) {
    f32 now;
    switch ((u32)State_step(StateStack_current(&p->state->queue))) {
    case 2:
        p->state->resume = 0;
        p->state->pause = 0;
        p->state->stop = 0;
        p->state->last = soundThread_getSeconds();
        p->state->elapsed = 0.0f;
        if (p->state->start) {
            p->state->start = 0;
            Sg2Sequence_play(p->state->id);
            BgmTask_applyVolume(p);
            State_set(StateStack_current(&p->state->queue), 3);
        }
        break;
    case 3:
        now = soundThread_getSeconds();
        p->state->elapsed += now - p->state->last;
        p->state->last = now;
        BgmTask_applyVolume(p);
        if (p->state->stop) {
            p->state->stop = 0;
            Sg2Sequence_stop(p->state->id);
            State_set(StateStack_current(&p->state->queue), 2);
        } else if (p->state->pause) {
            p->state->pause = 0;
            Sg2Sequence_pause(p->state->id, 3);
            State_set(StateStack_current(&p->state->queue), 4);
        }
        break;
    case 4:
        p->state->last = soundThread_getSeconds();
        if (p->state->resume) {
            Sg2Sequence_resume(p->state->id);
            p->state->resume = 0;
            State_set(StateStack_current(&p->state->queue), 3);
            /* matching device: retain the resume call before the epilogue */
            __asm__ volatile("");
        }
        break;
    }
}
