/* Belongs to normal.cpp. Alone because of its build.flags: -fno-schedule-insns keeps the two heights beside the time. */
#include "game/player/player.h"

static inline u128 withHeightFirst(u128 v) { return (u128)__builtin_mips5900_prot3w((VecWords)v); }
static inline f32 beginning(f32 zero, f32 duration)
{
    f32 time;
    /* matching device: the smaller one of 0 and the duration. */
    asm("min.s %0,%1,%2" : "=f"(time) : "f"(zero), "f"(duration));
    return time;
}

/* Begins to move from `start` to `end`: x and z in one tween, the height in the other. */
extern "C" void PointTween_startFrom(PointTween *self, u128 start, u128 end, TweenCurve curve, f32 duration)
{
    self->flat.value = start;
    VectorTween_start(&self->flat, end, curve, duration);

    u128 startHeight = withHeightFirst(start);
    f32 time = beginning(0.0f, duration);
    self->height.time = 0.0f;
    u128 endHeight;
    /* matching device: both heights are turned into the lowest word before one of them is taken out. */
    asm("prot3w %0,%1" : "=r"(endHeight) : "r"(end));
    asm("" : "+r"(startHeight) : "r"(endHeight));
    f32 from = getX(startHeight);
    f32 to = getX(endHeight);
    self->height.curve = curve;
    self->height.duration = duration;
    self->height.start = from;
    self->height.end = to;
    self->height.time = time;
    self->height.value = from;
}
