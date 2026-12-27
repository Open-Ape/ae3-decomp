#ifndef MOTION_TIME_H
#define MOTION_TIME_H

/* The time of a motion, which the game keeps in seconds, as a number of frames:

     motionFrames(time)    the frame that a motion has reached at a time
     motionTime(frames)    the time at which it reaches a frame

   Motions have 60 frames in a second. The factors are variables that motion_setFrameRate sets. In the NTSC-U and PAL versions
   they are always 60 and 1 / 60. The Japanese version, which is older, sets them to the frame rate of the screen and
   its inverse, and corrects the result with a third factor, 60 divided by the rate. */

#include "common.h"

#ifdef __cplusplus
extern "C" {
#endif
extern f32 D_00697008; /* 60, or the rate of the screen */
extern f32 D_00697004; /* its inverse */
#ifdef VERSION_SCPS_15096
extern f32 D_0069700C; /* 60 / rate */
#endif
#ifdef __cplusplus
}
#endif

#ifdef VERSION_SCPS_15096
static inline f32 motionFrames(f32 time) { return time * D_00697008 * D_0069700C; }
static inline f32 motionTime(f32 frames) { return frames * D_00697004 / D_0069700C; }
#else
static inline f32 motionFrames(f32 time) { return time * D_00697008; }
static inline f32 motionTime(f32 frames) { return frames * D_00697004; }
#endif

#endif
