#include "common.h"

void I3dVector_copy(void *arg0, void *arg1);

/* Takes the scale of the three axes and the offset out of a projection matrix, as the short form that is sent to VU1
 * with the camera. */
void I3dMatrix_getScaleAndOffset(f32 *__restrict arg0, f32 *__restrict arg1) {
    ((s32 *)arg0)[3] = 0;
    arg0[0] = arg1[0];
    arg0[1] = arg1[5];
    arg0[2] = arg1[10];
    I3dVector_copy(arg0 + 4, arg1 + 12);
}
