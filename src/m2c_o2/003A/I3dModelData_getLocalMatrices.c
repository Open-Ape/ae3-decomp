#include "common.h"

typedef struct {
    u128 r[4];
} Matrix;

typedef struct {
    u8 pad[0x10];
    Matrix *bones;
} Pose;

typedef struct {
    u8 pad[0x34];
    u32 count;
} Skel;

typedef struct {
    u8 pad[0x10];
    Pose *pose;
    u8 pad14[4];
    Skel *skel;
} Data;

/* Copies the matrices of the nodes of a model, relative to their parents, as the model was built, without any motion. */
s32 I3dModelData_getLocalMatrices(Data *d, Matrix *out) {
    u32 n = (d->skel->count << 8) >> 8;
    Matrix *src = d->pose->bones;
    u32 i;

    for (i = 0; i < n; i++) {
        Matrix *s = &src[i];
        Matrix *o = &out[i];
        u128 r0 = s->r[0];
        u128 r1 = s->r[1];
        u128 r2 = s->r[2];
        u128 r3 = s->r[3];
        o->r[0] = r0;
        o->r[1] = r1;
        o->r[2] = r2;
        o->r[3] = r3;
    }
    return 0;
}
