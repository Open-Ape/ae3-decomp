/* matching device: -O2 -G0 -fno-strict-aliasing --param max-pending-list-length=2 for the instruction order. */
#include "common.h"

typedef f32 Vec[4] __attribute__((aligned(16)));

void I3dMatrix_transformVector(Vec, Vec *, Vec);
void I3dVector_scaleXYZ(Vec, Vec, f32);

/* Projects a point with a matrix and stores x and y with 4 fraction bits, as the GS wants them; the mode decides
 * whether z and w get them too. */
void I3dMatrix_projectPoint(s32 *out, Vec *matrix, Vec input, s32 mode)
{
    Vec tmp;
    I3dMatrix_transformVector(tmp, matrix, input);
    I3dVector_scaleXYZ(tmp, tmp, 1.0f / tmp[3]);
    out[0] = (s32)(tmp[0] * 16.0f);
    out[1] = (s32)(tmp[1] * 16.0f);
    switch (mode) {
    case 0:
        out[3] = (s32)(tmp[3] * 16.0f);
        out[2] = (s32)(tmp[2] * 16.0f);
        break;
    case 1:
        out[3] = (s32)tmp[3];
        out[2] = (s32)tmp[2];
        break;
    }
}
