#include "common.h"

typedef struct Matrix {
    u128 row[4];
} Matrix;

typedef struct Skeleton {
    s32 unk0;
    void *bones;
} Skeleton;

typedef struct Animator {
    u8 pad0[0x4];
    s32 state;
    u8 pad8[0x4];
    s32 boneCount;
    u8 pad10[0x49];
    u8 ready;
    u8 pad5A[0xE];
    Matrix *matrices;
    u8 pad6C[0x58];
    s32 sourceCount;
    u8 padC8[0xC];
    Matrix *source;
    u8 padD8[0x54];
    void *transform;
    u8 pad130[0xC];
    Skeleton *skeleton;
} Animator;

void func_0023B680(Animator *self);
void *_ZN8Animator10getPostureEv(Animator *self);
void func_003AB830(void *posture, Matrix *matrices, void *transform);
void func_003AEEA8(void *bones, Matrix *matrices);

Matrix *func_0023CDB4(Animator *self)
{
    Matrix *src;
    s32 n;
    s32 i;

    if (!self->ready)
        func_0023B680(self);
    if (self->state == 1)
        return self->matrices;
    src = self->source;
    if (src != NULL) {
        n = self->sourceCount;
        for (i = 0; i < n; i++)
            self->matrices[i] = src[i];
    } else {
        func_003AEEA8(self->skeleton->bones, self->matrices);
    }
    if (self->boneCount > 0)
        func_003AB830(_ZN8Animator10getPostureEv(self), self->matrices, self->transform);
    self->state = 1;
    return self->matrices;
}
