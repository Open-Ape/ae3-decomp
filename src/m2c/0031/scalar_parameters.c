#include "common.h"
#include "m2c_macros.h"

extern f32 D_00697004;

/* Copy for derived classes of the constructor that takes the whole motion at normal speed. */
void MotionPart_construct_base(void *arg0) {
    M2C_FIELD(arg0, f32 *, 0) = (f32) D_00697004;
    M2C_FIELD(arg0, f32 *, 4) = 99999.0f;
    M2C_FIELD(arg0, f32 *, 8) = 1.0f;
}

/* Sets normal playback speed from the first frame at 1/60 second, using 99999 seconds as the upper limit for a whole
 * motion. */
void MotionPart_construct(void *arg0) {
    M2C_FIELD(arg0, f32 *, 0) = (f32) D_00697004;
    M2C_FIELD(arg0, f32 *, 4) = 99999.0f;
    M2C_FIELD(arg0, f32 *, 8) = 1.0f;
}

/* Copy for derived classes of the constructor that takes a motion from the given frame to its end. */
void MotionPart_constructFromFrame_base(void *arg0, f32 fparg0, f32 fparg1) {
    M2C_FIELD(arg0, f32 *, 0) = (f32) (D_00697004 * fparg1);
    M2C_FIELD(arg0, f32 *, 8) = fparg0;
    M2C_FIELD(arg0, f32 *, 4) = 99999.0f;
}

/* Stands for the rest of a motion from the given frame (60 per second) to its end, played at the given rate. */
void MotionPart_constructFromFrame(void *arg0, f32 fparg0, f32 fparg1) {
    M2C_FIELD(arg0, f32 *, 0) = (f32) (D_00697004 * fparg1);
    M2C_FIELD(arg0, f32 *, 8) = fparg0;
    M2C_FIELD(arg0, f32 *, 4) = 99999.0f;
}
