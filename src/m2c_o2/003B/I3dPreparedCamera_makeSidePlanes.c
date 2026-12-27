// I3dPreparedCamera_makeSidePlanes: four edge vectors (p0-p2, p2-p3, p3-p1, p1-p0), each normalized, become the columns of a 4x4 matrix
// (row 3 = 0) passed with a1 to vu0_multiplyMatrices. Matches with 040921 -O2 -G0 (also with x030926 -O2 -G0).
#include "common.h"
typedef float FVEC[4] __attribute__((aligned(16)));
typedef float FMAT[4][4] __attribute__((aligned(16)));
void vu0_crossProduct(float *v0, float *v1, float *v2);
void vu0_normalizeVector(float *v0, float *v1);
void vu0_multiplyMatrices(float *v0, FMAT m, float *v1);
void I3dPreparedCamera_makeSidePlanes(float *out, float *a1, float *p0, float *p1, float *p2, float *p3)
{
    FVEC v[4];
    FMAT m;
    int i;
    vu0_crossProduct(v[0], p0, p2);
    vu0_crossProduct(v[1], p2, p3);
    vu0_crossProduct(v[2], p3, p1);
    vu0_crossProduct(v[3], p1, p0);
    for (i = 0; i < 4; i++) {
        vu0_normalizeVector(v[i], v[i]);
        m[0][i] = v[i][0];
        m[1][i] = v[i][1];
        m[2][i] = v[i][2];
        m[3][i] = 0.0f;
    }
    vu0_multiplyMatrices(out, m, a1);
}
