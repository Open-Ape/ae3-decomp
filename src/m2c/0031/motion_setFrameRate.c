#include "common.h"

extern f32 D_00697000;
extern f32 D_00697004;
extern f32 D_00697008;
extern f32 D_0069700C;

/* matching device: the round trip stays in one FPU register (cvt.w.s / cvt.s.w), as in angle_wrap.c */
static inline f32 Whole(f32 v)
{
    __asm__("cvt.w.s %0,%0\n\tcvt.s.w %0,%0" : "+f"(v));
    return v;
}

/* Calculates the factors between frames of a motion, 60 per second, and frames of the game; called whenever a model
 * gets its motions. */
void motion_setFrameRate(f32 fps)
{
#ifdef VERSION_SCPS_15096
    fps += 0.9999990f;
    f32 rate = 60.0f;
    /* matching device: the two conversions of Whole, one at a time, so that a load can go between them. */
    __asm__("cvt.w.s %0,%0" : "+f"(fps));
    __asm__("cvt.s.w %0,%0" : "+f"(fps));
    D_00697008 = fps;
    D_00697004 = 1.0f / fps;
    D_0069700C = rate / fps;
#else
    f32 step = 0.016666666f;

    fps = Whole(fps + 0.9999990f);
    /* matching device: preserve the neighboring load and store order. */
    __asm__("" : "+f"(fps));
    D_00697008 = 60.0f;
    D_00697004 = step;
    D_0069700C = fps * step;
    D_00697000 = 1.0f / fps;
#endif
}
