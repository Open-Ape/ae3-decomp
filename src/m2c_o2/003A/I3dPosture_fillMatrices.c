#include "common.h"

typedef struct { u128 pos, quat; f32 scale[4]; } Transform;
typedef struct { u128 row[4]; } Matrix;

void I3dMatrix_fromQuaternionAndPosition(Matrix *, const u128 *, const u128 *);
void vu0_scaleVector(u128 *, const u128 *, f32);

/* Turns postures into the local matrices of the nodes that a list assigns to them; entries with 0xFFFF belong to no
 * node and are left out. */
void I3dPosture_fillMatrices(Transform *first, Matrix *matrices, const u16 *indices)
{
    f32 unit = 1.0f;
    s32 n = *indices;
    if (n) {
        Transform *p = first;
        const u16 *next = indices + 1;
        s32 count = n;
        do {
            u32 i = *next++;
            if (i != 0xFFFF) {
                Matrix *m = matrices + i;
                I3dMatrix_fromQuaternionAndPosition(m, &p->quat, &p->pos);
                if (p->scale[0] != unit)
                    vu0_scaleVector(&m->row[0], &m->row[0], p->scale[0]);
                if (p->scale[1] != unit)
                    vu0_scaleVector(&m->row[1], &m->row[1], p->scale[1]);
                if (p->scale[2] != unit)
                    vu0_scaleVector(&m->row[2], &m->row[2], p->scale[2]);
            }
            ++p;
        } while (--count);
    }
}
