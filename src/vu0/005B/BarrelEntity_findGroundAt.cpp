/* matching device: -Os -G0 -mvu0-use-vf1-vf31 keeps the sample and endpoint in VU registers. */
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* Inferred from the sample callback, the collision result and the path reload. */
struct Hit { s128 point; u8 pad[0x1C]; u8 valid; };
struct Frame { Vec pos; Vec extra[2]; };
struct Track {
    void *pad[6];
    f32 (*duration)(void *);
    void (*sample)(void *, Frame *, s32, f32);
};
struct Path { Track *vt; };
struct Owner { u8 pad[0x154]; Path **path; };
struct Work {
    Frame frame;
    Vec source;
    Hit hit;
    f32 timer;
    Vec value;
};

extern "C" {
void Timer_set(f32 *, f32);
f32 Timer_get(f32 *);
f32 Timer_clamp(f32 *, f32, f32);
void LineHit_construct(Hit *, s128, s128, s32, s32, u8);

/* Returns the ground below the point of the path that belongs to a time, or the point itself if there is no ground. */
s128 BarrelEntity_findGroundAt(Owner *self, f32 startTime)
{
    Work w;
    Timer_set(&w.timer, startTime);
    Path *path = *self->path;
    Timer_clamp(&w.timer, 0.0f, path->vt->duration(path));
    Path **link = self->path;
    f32 time = Timer_get(&w.timer);
    path = *link;
    path->vt->sample(path, &w.frame, 0x111, time);
    Vec pos = w.frame.pos;
    w.source = pos;
    /* matching device: use ppacw to build the downward offset. */
    Vec offset = (Vec)m2c_ee_vec4_bits(0.0f, -500.0f, 0.0f, 1.0f);
    /* matching device: forward the sampled position in a1 after storing its source copy. */
    register s128 from asm("a1") = (s128)pos;
    __asm__("" : "+r"(from) : "m"(w.source));
    w.value = pos;
    Vec end = __builtin_mips5900_vadd(15, pos, offset, pos);
    LineHit_construct(&w.hit, from, (s128)end, 0, 0, 0);
    Vec result = w.value;
    /* matching device: keep the fallback in the VU until the hit flag is tested. */
    __asm__("" : "+j"(result));
    if (w.hit.valid)
        return w.hit.point;
    return (s128)result;
}
}
