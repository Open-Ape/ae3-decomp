// I3dPreparedCamera_makeProjections: builds two optional 4x4 matrices from frustum vectors: a perspective matrix (m0, from a0..a3)
// and a depth-mapping matrix (m1, from a2, a3, b0, b1); either output may be NULL.
#include "common.h"

void I3dPreparedCamera_makeProjections(float *a0, float *a1, float *a2, float *a3, float *b0, float *b1, float m0[4][4], float m1[4][4])
{
    if (m0 != 0) {
        float x0 = a0[0], y0 = a0[1], z0 = a0[2];
        float x1 = a1[0], y1 = a1[1], z1 = a1[2];
        float x2 = a2[0], y2 = a2[1], z2 = a2[2];
        float x3 = a3[0], y3 = a3[1], z3 = a3[2];
        float rx = 1.0f / (x0 - x1);
        float ry = 1.0f / (y0 - y1);
        float rz = 1.0f / (z0 - z1);
        m0[0][0] = z0 * (x2 - x3) * rx;
        m0[0][1] = 0;
        m0[0][2] = 0;
        m0[0][3] = 0;
        m0[1][0] = 0;
        m0[1][1] = z0 * (y2 - y3) * ry;
        m0[1][2] = 0;
        m0[1][3] = 0;
        m0[2][0] = (x0 * x3 - x1 * x2) * rx;
        m0[2][1] = (y0 * y3 - y1 * y2) * ry;
        m0[3][2] = z0 * z1 * (z3 - z2) * rz;
        m0[2][3] = 1.0f;
        m0[3][0] = 0;
        m0[3][1] = 0;
        m0[3][3] = 0;
        m0[2][2] = (z2 * z0 - z3 * z1) * rz;
    }
    if (m1 != 0) {
        float x2 = a2[0], y2 = a2[1], z2 = a2[2];
        float x3 = a3[0], y3 = a3[1], z3 = a3[2];
        float x4 = b0[0], y4 = b0[1], z4 = b0[2];
        float x5 = b1[0], y5 = b1[1], z5 = b1[2];
        float rx = 1.0f / (x2 - x3);
        float ry = 1.0f / (y2 - y3);
        float rz = 1.0f / (z2 - z3);
        float d = (z4 - z5) / 4096.0f;
        z4 -= d;
        z5 += d;
        m1[0][0] = (x4 - x5) * rx;
        m1[0][1] = 0;
        m1[0][2] = 0;
        m1[0][3] = 0;
        m1[1][0] = 0;
        m1[1][1] = (y4 - y5) * ry;
        m1[1][2] = 0;
        m1[1][3] = 0;
        m1[2][0] = 0;
        m1[2][1] = 0;
        m1[2][2] = (z4 - z5) * rz;
        m1[2][3] = 0;
        m1[3][0] = (x2 * x5 - x3 * x4) * rx;
        m1[3][1] = (y2 * y5 - y3 * y4) * ry;
        m1[3][2] = (z2 * z5 - z3 * z4) * rz;
        m1[3][3] = 1.0f;
    }
}
