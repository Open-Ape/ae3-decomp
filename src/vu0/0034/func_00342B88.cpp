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
Matrix *func_00344E88(Mover *);
void func_00441F40(Matrix *);
void func_00441F70(Matrix *, Matrix *, Matrix *);
s32 func_0033A4D0(void *, const char *);
void func_0033A868(Matrix *, void *, s32);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
s128 func_0044BD3C(f32, f32, f32, f32);
}

static inline f32 radians(f32 degrees)
{
    return degrees * 0.017453291f;
}

/* matching device: give the guard byte of the static table its address name. */
asm("D_00741F40 = _ZGVZ13func_00342B88E5table");

extern "C" void func_00342B88(Mover *self)
{
    void *node = self->model->node;
    Matrix *root = func_00344E88(self);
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
        func_00441F40(&basis);
        f32 s = func_0036DA14(angle);
        f32 c = func_0036DBF4(angle);
        u128 x = vec4(c, 0.0f, -s, 0.0f);
        u128 y = func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f);
        u128 z = func_0044BD3C(s, 0.0f, c, 0.0f);
        u128 w = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
        basis.x = x;
        basis.y = y;
        basis.z = z;
        basis.pos = w;
        local = basis;
        if (i == 4)
            local.pos = vec4(-0.7f, 0.75f, -0.5f, 1.0f);
        func_0033A868(&joint, skeleton, func_0033A4D0(skeleton, table[i].name));
        func_00441F40(&basis);
        func_00441F70(&basis, &joint, &local);
        self->joints[i + 2] = basis;
    }
}
