#include "common.h"

/* The sampler writes three quadwords. The middle one is used by the rotation matrix. */
struct Key { u128 position, rotation, scale; };
struct Matrix { u128 row[4]; };

extern "C" void func_00107948(void *, s32, Key *);
extern "C" void func_00441F40(Matrix *);
extern "C" Matrix *func_00359E74(Matrix *, u128);

extern "C" Matrix func_00107670(void *timer, s32 index)
{
    Key key;
    /* matching device: keep the stack copy in the constructor's delay slot. */
    volatile u128 savedRotation;
    Matrix matrix;

    func_00107948(timer, index, &key);
    u128 rotation = key.rotation;
    savedRotation = rotation;
    func_00441F40(&matrix);
    return *func_00359E74(&matrix, rotation);
}
