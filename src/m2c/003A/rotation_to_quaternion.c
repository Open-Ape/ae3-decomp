#include "common.h"

/* Matrix rows and quaternions share one lane type. The compiler relies on it: a store to one lane of the result
 * cannot touch another lane of the matrix, which decides the load order in each case below. */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Vec4;
typedef struct { Vec4 row[4]; } Matrix;

extern void I3dVector_negate(Vec4 *out, const Vec4 *q);
extern void I3dQuaternion_normalize(Vec4 *out, const Vec4 *q);

/* Unit quaternion of a rotation matrix; divides by the largest component when w is close to zero. */
void I3dQuaternion_fromMatrix(Vec4 *out, const Matrix *m)
{
    Vec4 q;
    f32 ww = (m->row[0].x + m->row[1].y + m->row[2].z + m->row[3].w) * 0.25f;
    f32 xx = (m->row[0].x - m->row[1].y - m->row[2].z + m->row[3].w) * 0.25f;
    f32 yy = (m->row[1].y - m->row[0].x - m->row[2].z + m->row[3].w) * 0.25f;
    f32 zz = (-m->row[0].x - m->row[1].y + m->row[2].z + m->row[3].w) * 0.25f;
    f32 k;
    s32 largest = 0;

    if (ww < 0.01f) {
        if (yy < xx) {
            largest = 1;
            if (!(zz < xx))
                largest = 3;
        } else {
            largest = 2;
            if (!(zz < yy))
                largest = 3;
        }
    }
    switch (largest) {
    case 0:
        q.w = __builtin_sqrtf(ww);
        k = 0.25f / q.w;
        q.x = (m->row[1].z - m->row[2].y) * k;
        q.y = (m->row[2].x - m->row[0].z) * k;
        q.z = (m->row[0].y - m->row[1].x) * k;
        break;
    case 3:
        q.z = __builtin_sqrtf(zz);
        k = 0.25f / q.z;
        q.x = (m->row[0].z + m->row[2].x) * k;
        q.y = (m->row[2].y + m->row[1].z) * k;
        q.w = (m->row[0].y - m->row[1].x) * k;
        break;
    case 2:
        q.y = __builtin_sqrtf(yy);
        k = 0.25f / q.y;
        q.x = (m->row[0].y + m->row[1].x) * k;
        q.z = (m->row[1].z + m->row[2].y) * k;
        q.w = (m->row[2].x - m->row[0].z) * k;
        break;
    case 1:
        q.x = __builtin_sqrtf(xx);
        k = 0.25f / q.x;
        q.y = (m->row[0].y + m->row[1].x) * k;
        q.z = (m->row[2].x + m->row[0].z) * k;
        q.w = (m->row[1].z - m->row[2].y) * k;
        break;
    }
    if (q.w < 0.0f)
        I3dVector_negate(&q, &q);
    I3dQuaternion_normalize(out, &q);
}
