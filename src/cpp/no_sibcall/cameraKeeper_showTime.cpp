/* matching device: -fno-optimize-sibling-calls keeps the final field of view call. */
#include "common.h"
#include "m2c_ee_packed.h"
#include "cinema_clock.h"

/* Inferred from the position, target and field of view setters. */
struct Shot {
    f32 x, z, targetX, targetY, targetZ, fov;
};

struct Track {
    s32 active;
    Shot *samples;
};

struct Camera {
    u8 pad[0x40];
    Track track;
};

extern "C" void cameraKeeper_setPosition(Camera *, s128);
extern "C" void cameraKeeper_setTarget(Camera *, s128);
extern "C" void cameraKeeper_setFieldOfView(Camera *, f32);
/* matching device: keep the out-of-line integer absolute value calls. */
extern "C" s32 frameAbs(s32) asm("abs");

static inline Shot *sample(Track *track, s32 i)
{
    return (Shot *)(i * sizeof(Shot) + (u32)track->samples);
}

static inline bool cut(Track *track, s32 i)
{
    return (frameAbs((s32)(sample(track, i)[1].x - sample(track, i)[0].x)) >= 5)
         | (frameAbs((s32)(sample(track, i)[1].z - sample(track, i)[0].z)) >= 5)
         | (frameAbs((s32)(sample(track, i)[1].targetX - sample(track, i)[0].targetX)) >= 5)
         | (frameAbs((s32)(sample(track, i)[1].targetY - sample(track, i)[0].targetY)) >= 5);
}

static inline f32 blend(f32 a, f32 b, f32 t)
{
    return a + (b - a) * t;
}

template <int N> static inline s128 position(Shot *a)
{
    return m2c_ee_vec4_bits(a[N].x, 8.0f, a[N].z, 0.0f);
}

template <int N> static inline s128 target(Shot *a)
{
    return m2c_ee_vec4_bits(a[N].targetX, a[N].targetY, a[N].targetZ, 0.0f);
}

/* Puts the film camera at a frame number with a fraction, blending two recorded frames unless there is a cut between
 * them; used for 50 Hz television. */
extern "C" void cameraKeeper_showTime(Camera *camera, f32 time)
{
    s32 i = (s32)time;
    if (i >= D_006A59F8->frames)
        i = D_006A59F8->frames - 1;

    f32 t = time - (s32)time;
    s128 pos;
    if (t == 0.0f)
        pos = position<0>(sample(&camera->track, i));
    else {
        Track *track = &camera->track;
        if (cut(track, i)) {
            if (t <= 0.5f)
                pos = position<0>(sample(track, i));
            else
                pos = position<1>(sample(track, i));
        } else {
            Shot *a = sample(track, i);
            f32 x1 = a[1].x;
            f32 x0 = a[0].x;
            f32 z1 = a[1].z;
            f32 z0 = a[0].z;
            f32 z = blend(z0, z1, t);
            f32 x = blend(x0, x1, t);
            pos = m2c_ee_vec4_bits(x, 8.0f, z, 0.0f);
        }
    }
    cameraKeeper_setPosition(camera, pos);
    t = time - (s32)time;
    s128 aim;
    if (t == 0.0f)
        aim = target<0>(sample(&camera->track, i));
    else {
        Track *track = &camera->track;
        if (cut(track, i)) {
            if (t <= 0.5f)
                aim = target<0>(sample(track, i));
            else
                aim = target<1>(sample(track, i));
        } else {
            Shot *a = sample(track, i);
            f32 x1 = a[1].targetX;
            f32 x0 = a[0].targetX;
            f32 y1 = a[1].targetY;
            f32 y0 = a[0].targetY;
            f32 z1 = a[1].targetZ;
            f32 z0 = a[0].targetZ;
            f32 z = blend(z0, z1, t);
            f32 y = blend(y0, y1, t);
            f32 x = blend(x0, x1, t);
            aim = m2c_ee_vec4_bits(x, y, z, 0.0f);
        }
    }
    cameraKeeper_setTarget(camera, aim);
    cameraKeeper_setFieldOfView(camera, sample(&camera->track, i)->fov);
}
