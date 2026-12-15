#include "common.h"

typedef struct { u128 r[4]; } Mat_0023B3E8;
typedef struct {
    s32 n;
    u16 *idx;
    s32 m8;
    Mat_0023B3E8 *out;
} Obj_0023B3E8;

Mat_0023B3E8 *func_0023B3E8(Obj_0023B3E8 *o, Mat_0023B3E8 *src)
{
    s32 i;
    for (i = 0; i < o->n; i++) {
        if (o->idx[i] != 0xFFFF) {
            o->out[i] = src[o->idx[i]];
        }
    }
    return o->out;
}
