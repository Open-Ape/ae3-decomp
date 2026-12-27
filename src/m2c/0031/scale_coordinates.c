#include "motion_time.h"

/* Copy for derived classes of the constructor that takes the frames of a motion between two given ones. */
void MotionPart_constructBetweenFrames_base(float *out, float z, float x, float y) {
    float scale = D_00697004;
    out[0] = scale * x;
    out[1] = scale * y;
    out[2] = z;
}

/* Stands for the piece of a motion between two frames (60 per second), played at the given rate. */
void MotionPart_constructBetweenFrames(float *out, float z, float x, float y) {
    float scale = D_00697004;
    out[0] = scale * x;
    out[1] = scale * y;
    out[2] = z;
}

/* Copy for derived classes of the constructor of a time span within a motion; nothing calls it. */
void FrameRange_construct_base(float *out, float x, float y) {
    float first = motionTime(x);
    float second = motionTime(y);
    out[0] = first;
    out[1] = second;
}

/* Describes a span of a motion by its first and last frame, kept in seconds; attacks use it to say when they can hit. */
void FrameRange_construct(float *out, float x, float y) {
    float first = motionTime(x);
    float second = motionTime(y);
    out[0] = first;
    out[1] = second;
}
