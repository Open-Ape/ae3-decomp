#include "common.h"

s32 vu0_transformVector(f32 *v, void *a1, void *a2);

typedef union { s32 i; f32 f; } IF;
/* Brings a point to the screen: x and y as GS coordinates with four fraction bits, z and w likewise or as whole numbers. */
void vu0_projectPoint(IF *out, void *a1, void *a2, s32 mode) {
    f32 v[4];
    f32 inv;

    vu0_transformVector(v, a1, a2);
    inv = 1.0f / v[3];
    v[0] *= inv;
    v[1] *= inv;
    v[2] *= inv;
    out[0].i = v[0] * 16.0f;
    out[1].i = v[1] * 16.0f;
    switch (mode) {
    case 0:
        out[2].i = v[2] * 16.0f;
        out[3].i = v[3] * 16.0f;
        break;
    case 1:
        out[2].i = v[2];
        out[3].i = v[3];
        break;
    }
}
