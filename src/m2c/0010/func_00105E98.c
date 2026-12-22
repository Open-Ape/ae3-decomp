#include "common.h"

/* A throw under constant gravity. The field meanings are inferred from the formulas. */
typedef struct {
    f32 start;   /* 0x00: launch height */
    f32 end;     /* 0x04: landing height */
    f32 time;    /* 0x08: total time */
    f32 peak;    /* 0x0C: greatest height */
    f32 gravity; /* 0x10 */
    f32 speed;   /* 0x14: launch speed */
} Throw;

/* Solves the two unknowns of a throw: 0 = start and speed, 1 = peak and speed, 2 = time and speed. */
void func_00105E98(Throw *p, s32 unknown)
{
    f32 g = p->gravity;
    f32 peak = p->peak;
    f32 start = p->start;
    f32 time = p->time;
    f32 end = p->end;

    switch (unknown) {
    case 0: {
        f32 accel = -g;
        f32 rise = time - __builtin_sqrtf((peak - start) / (accel * 0.5f));
        f32 speed = accel * rise;
        p->speed = speed;
        p->start = speed * rise * -0.5f + peak;
        break;
    }
    case 1: {
        f32 accel = -g;
        f32 change = accel * time;
        f32 rise = (end - change * time * 0.5f - start) / change;
        f32 speed = accel * rise;
        p->speed = speed;
        p->peak = start - speed * rise * 0.5f;
        break;
    }
    case 2: {
        f32 rise = __builtin_sqrtf((peak - start + (peak - start)) / g);
        f32 fall = __builtin_sqrtf((peak - end + (peak - end)) / g);
        p->time = rise + fall;
        /* matching device: finish the sum before the product takes over the register of rise. */
        __asm__("" : "+f"(rise));
        p->speed = g * rise;
        break;
    }
    }
}
