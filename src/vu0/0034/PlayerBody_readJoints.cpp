/* Copies the root pose into the mover's joints and derives nine tracked joints from the skeleton. */
/* matching device: -mvu0-use-vf1-vf31 enables the EE vector operations. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

static inline u128 pack(f32 x, f32 y)
{
    u128 r;
    /* matching device: pack the two scalar words directly. */
    asm("ppacw %0,%1,%2" : "=r"(r) : "r"(y), "r"(x));
    return r;
}

static inline u128 vec4(f32 x, f32 y, f32 z, f32 w)
{
    u128 lo = pack(x, y);
    u128 hi = pack(z, w);
    return (u128)__builtin_mips5900_ppacw((Words)hi, (Words)lo);
}

struct Matrix {
    u128 x, y, z, pos;
};

/* A tracked joint and its extra turn around the Y axis. */
struct Joint {
    const char *name;
    f32 angle;
};

struct Model {
    s32 unk0;
    void *node;
};

/* Field names inferred from the pose copy. */
struct Mover {
    u8 pad0[0x2E4];
    Model *model;
    u8 pad2E8[0x300 - 0x2E8];
    u128 ground;
    u8 pad310[0x490 - 0x310];
    Matrix joints[11];
};

extern "C" {
Matrix *PlayerBody_getModelMatrix(Mover *);
void Matrix_construct(Matrix *);
void Matrix_multiply(Matrix *, Matrix *, Matrix *);
s32 ModelNode_findJoint(void *, const char *);
void ModelNode_getWorldJoint(Matrix *, void *, s32);
f32 fastSin(f32);
f32 fastCos(f32);
s128 simd_Vector_make(f32, f32, f32, f32);
}

static inline f32 radians(f32 degrees)
{
    return degrees * 0.017453291f;
}

/* matching device: give the guard byte of the static table its address name. */
asm("D_00741F40 = _ZGVZ21PlayerBody_readJointsE5table");

extern "C" void PlayerBody_readJoints(Mover *self)
{
    void *node = self->model->node;
    Matrix *root = PlayerBody_getModelMatrix(self);
    self->joints[0] = *root;
    self->joints[1].x = self->joints[0].x;
    self->joints[1].y = self->joints[0].y;
    self->joints[1].z = self->joints[0].z;
    self->joints[1].pos = self->ground;
    /* matching device: the label gives the table its address name. */
    static Joint table[9] asm("D_00741F48") = {
        { "jnt_head", 0.0f },
        { "jnt_spin2", 0.0f },
        { "jnt_spin2", radians(180.0f) },
        { "jnt_pelvis", 0.0f },
        { "loc_handL", 0.0f },
        { "loc_handL", 0.0f },
        { "loc_handR", 0.0f },
        { "jnt_footL2", 0.0f },
        { "jnt_footR2", 0.0f },
    };
    void *skeleton = node;
    for (s32 i = 0; i < 9; i++) {
        Matrix local, basis, joint;
        f32 angle = table[i].angle;
        Matrix_construct(&basis);
        f32 s = fastSin(angle);
        f32 c = fastCos(angle);
        u128 x = vec4(c, 0.0f, -s, 0.0f);
        u128 y = simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f);
        u128 z = simd_Vector_make(s, 0.0f, c, 0.0f);
        u128 w = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
        basis.x = x;
        basis.y = y;
        basis.z = z;
        basis.pos = w;
        local = basis;
        if (i == 4)
            local.pos = vec4(-0.7f, 0.75f, -0.5f, 1.0f);
        ModelNode_getWorldJoint(&joint, skeleton, ModelNode_findJoint(skeleton, table[i].name));
        Matrix_construct(&basis);
        Matrix_multiply(&basis, &joint, &local);
        self->joints[i + 2] = basis;
    }
}
