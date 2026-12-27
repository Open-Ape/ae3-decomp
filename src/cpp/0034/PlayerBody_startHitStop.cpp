#include "common.h"
#include "m2c_macros.h"
struct Track {
    f32 t, duration;
    f32 (*curve)(f32);
    f32 current, start, end, target;
};
struct Obj { u8 pad[0x2C4]; Track a; u8 pad2[0x4F0]; s32 count; Track b; };
extern "C" {
extern f32 game_pictureRate, game_pictureTime;
f32 easeLinear(f32);
f32 easeInOutEarly(f32);
}
extern "C" void PlayerBody_startHitStop(Obj *self, s32 frames)
{
    f32 duration;
    f32 t;
    f32 zero = 0.0f;
    duration = (f32)frames * game_pictureTime;
    t = zero <? duration;
    self->a.curve = easeLinear;
    self->b.end = 1.0f;
    self->b.curve = easeInOutEarly;
    self->b.current = 0.0f;
    self->b.start = 0.0f;
    self->count = (s32)(((f32)frames + 0.499999f) * game_pictureRate * 0.016666666f);
    /* matching device: keep the first clear of the second timer. */
    *(volatile f32 *)&self->b.t = 0.0f;
    self->b.duration = duration;
    self->a.duration = duration;
    self->b.t = t;
    self->a.current = 0.4f;
    self->a.end = 0.0f;
    self->a.t = t;
    self->a.start = 0.4f;
}
