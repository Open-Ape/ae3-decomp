/*
 * Belongs to model.cpp: three functions that give the matrix of the model or of a joint. They are here because of build.flags: only with
 * a short list of pending stores are the rows of the first matrix stored in this order.
 */
#include "game/player/player.h"

extern "C" {
AxisMatrix *Animator_getLocalMtxArray(void *joints);        /* all matrices against the parents */
AxisMatrix *Animator_getModelMtxArray(void *joints);        /* all matrices against the model */
extern s8 D_00741E50, D_00741EA0, D_00741EF0;                   /* whether the matrices are made already */
extern AxisMatrix D_00741E60, D_00741EB0, D_00741F00;
}

static inline u128 rotated(u128 v) { return (u128)__builtin_mips5900_prot3w((VecWords)v); }
static inline u128 upperHalves(u128 a, u128 b) { return (u128)__builtin_mips5900_pcpyud((VecPairs)a, (VecPairs)b); }

/* The matrix that changes nothing: it is made when it is needed for the first time, and given back for everything that is not there.
 * matching device: the rows go through these registers in this order. */
#define MAKE_IDENTITY(ready, identity, publishFirstRowLast) \
    do { \
        AxisMatrix m; \
        u128 x, z; \
        register u128 y asm("t6"); \
        register u128 position asm("t7"); \
        Matrix_construct(&m); \
        *(volatile s8 *)&ready = 1; \
        u128 unit = rotated((u128)vecUnit); \
        position = upperHalves(0, unit); \
        y = upperHalves(position, 0); \
        asm("" : "+r"(position) : "r"(y)); \
        identity.y = y; \
        asm("" : "+r"(y) : "m"(identity.y)); \
        x = rotated(y); \
        z = rotated(x); \
        asm("" : "+r"(y) : "r"(z)); \
        m.y = y; \
        identity.z = z; \
        identity.position = position; \
        publishFirstRowLast \
        identity.x = x; \
        m.position = position; \
        m.x = x; \
        m.z = z; \
    } while (0)

extern "C" {

/* Where the model is. */
AxisMatrix *ModelNode_getMatrix(ModelNode *self)
{
    if (!D_00741E50)
        MAKE_IDENTITY(D_00741E50, D_00741E60, );
    return self->model ? &self->model->matrix : &D_00741E60;
}

/* The matrix of a joint against the joint on which it hangs. */
AxisMatrix *ModelNode_getJointPose(ModelNode *self, s32 joint)
{
    if (!D_00741EA0)
        MAKE_IDENTITY(D_00741EA0, D_00741EB0, asm("" : "+r"(x) : "m"(D_00741EB0.position)););
    if (!self->model || joint < 0)
        return &D_00741EB0;
    return Animator_getLocalMtxArray((void *)self->model->joints) + joint;
}

/* The matrix of a joint against the model. */
AxisMatrix *ModelNode_getJoint(ModelNode *self, s32 joint)
{
    if (!D_00741EF0)
        MAKE_IDENTITY(D_00741EF0, D_00741F00, asm("" : "+r"(x) : "m"(D_00741F00.position)););
    if (!self->model || joint < 0)
        return &D_00741F00;
    return Animator_getModelMtxArray((void *)self->model->joints) + joint;
}

}
