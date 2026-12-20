#include "common.h"

struct Matrix {
    u128 r[4];
};

extern "C" void func_00441F40(Matrix *);
extern "C" Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    func_00441F40(&r);
    func_00441F70(&r, &a, &b);
    return r;
}

/* The 48-byte records and parent traversal suggest a skeleton. */
struct Bone {
    u8 pad[0x20];
    s32 parent;
    u8 gap[0xC];
};
struct Skeleton { u8 pad[0x10]; Bone *bones; };
struct Model { u8 pad[0xC0]; Skeleton skeleton; };
struct Self {
    u8 pad[0x50];
    Matrix world;
    u8 pad90[0xFC - 0x90];
    Model *model;
};
extern "C" Matrix *func_0023CDB4(Model *);

extern "C" Matrix func_00109174(Self *self, s32 index)
{
    Model *model = self->model;
    Skeleton *skeleton = &model->skeleton;
    Matrix *poses = func_0023CDB4(model);
    Matrix result = poses[index];
    if (skeleton->bones[index].parent != -1) {
        do {
            index = skeleton->bones[index].parent;
            result = poses[index] * result;
        } while (skeleton->bones[index].parent != -1);
    }
    result = self->world * result;
    return result;
}
