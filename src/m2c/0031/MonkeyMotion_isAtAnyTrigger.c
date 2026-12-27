#include "common.h"

extern f32 game_pictureTime;

typedef struct {
    u8 pad[0xF8];
    f32 speed;
    u8 padFC[4];
    f32 time;
} Clock;

typedef struct {
    Clock *clock;
    f32 marks[6];
    s32 count;
} Marks;

/* True in a frame in which the motion reaches one of its trigger events, for example to fire a shot. */
s32 MonkeyMotion_isAtAnyTrigger(Marks *m) {
    f32 step = game_pictureTime * m->clock->speed;
    f32 now = m->clock->time;
    s32 n = m->count;
    s32 i = 0;

    if (i < n) {
    loop:
        {
            s32 off = i * sizeof(f32);
            f32 t = ((Marks *)((u8 *)m + off))->marks[0];
            i++;
            if (t <= now && now < t + step)
                return 1;
        }
        if (i < n)
            goto loop;
    }
    return 0;
}
