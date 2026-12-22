#include "common.h"

typedef struct {
    s32 unk0;
    f32 speed;
    f32 length;
    s32 unkC;
    s32 frame;
    s32 unk14;
#ifndef VERSION_SCPS_15096
    f32 time;
#endif
    void *group;
    f32 anim_length;
    s32 start_mark;
    s32 end_mark;
    f32 anim_frame;
    s32 tenths;
    s32 seconds;
    s32 tens;
} Timer;

/* matching device: the pointer types are inferred here; the definitions use other types, and func_0038DBF8 takes the
 * float before the integer. */
void func_0038D9CC(void *, s32);
void func_0038DAC8(void *, s32, s32);
void func_0038DBF8(void *, s32, f32);
void func_0038EBB8(void *, f32, f32);
void func_0038EFC8(void *, f32);
void func_0038F028(void *, s32, f32);
void func_0038F5D4(void *, s32, f32);

/* Draws the cinema clock: tens of seconds, seconds and tenths, up to 15 seconds. */
void func_0013273C(Timer *timer, f32 x, f32 y, f32 alpha) {
    f32 progress = timer->speed / timer->length;
    s32 frame;
    s32 seconds;

    func_0038D9CC(timer->group, 8);
    func_0038EBB8(timer->group, x, y);
    func_0038DBF8(timer->group, 0, alpha);
    func_0038EFC8(timer->group, progress);
    if (timer->frame > 0) {
        func_0038F028(timer->group, timer->start_mark, timer->anim_frame);
    } else {
        func_0038DAC8(timer->group, timer->start_mark, 8);
    }
    if (timer->frame < 900) {
        func_0038F028(timer->group, timer->end_mark, timer->anim_frame);
    } else {
        func_0038DAC8(timer->group, timer->end_mark, 8);
    }
    if (timer->anim_frame >= timer->anim_length) {
        timer->anim_frame = 0.0f;
    } else {
        timer->anim_frame += 1.0f;
    }
    frame = timer->frame;
    if (frame >= 899) {
        frame = 900;
    }
    func_0038F5D4(timer->group, timer->tens, frame / 600);
    seconds = frame / 60;
    func_0038F5D4(timer->group, timer->seconds, seconds % 10);
    func_0038F5D4(timer->group, timer->tenths, (s32)((frame * 0.0166666657f - seconds) * 10.0f));
}
