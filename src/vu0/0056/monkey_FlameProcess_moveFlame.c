#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef union { s128 row[4]; Vec vec[4]; } Matrix;
typedef struct { u8 pad[0x14]; void *model; } Actor;

/* The joint lookup uses a name at 0xA0 in the parameter block. */
typedef struct {
    void *vt;
    Actor *actor;
    u8 pad08[0x10];
    u8 *params;
    u8 pad1C[4];
    u128 direction, origin;
    u8 pad40[0x58];
    u16 transform[2];
} Action;

Matrix Puppet_markMatrixByName(void *, const void *);
u128 multiplyMatrixVector(Vec *, u128);
void Matrix_construct(void *);
void Matrix_fromYAxis(Matrix *, u128, u128);
void *EffectHandle_placement(u16 *);
s128 simd_withW(s128, f32);

void monkey_FlameProcess_moveFlame(Action *self)
{
    Matrix joint, result;
    u128 origin, direction;
    Matrix *out;
    /* matching device: use the VU0 constant register with -mvu0-use-vf1-vf31. */
    register Vec unit asm("vf0");

    /* matching device: build the z axis in vf1. The masks define xyw and then z. */
    register Vec axis asm("vf1") = unit;
    joint = Puppet_markMatrixByName(self->actor->model, self->params + 0xA0);
    origin = multiplyMatrixVector(joint.vec, (u128)unit);
    axis = __builtin_mips5900_vsub(11, unit, unit, axis);
    axis = __builtin_mips5900_vaddbc(4, unit, unit, 8, axis);
    direction = multiplyMatrixVector(joint.vec, (u128)axis);
    self->direction = direction;
    self->origin = origin;

    Matrix_construct(&result);
    Matrix_fromYAxis(&result, direction, origin);
    out = EffectHandle_placement(self->transform);
    out->row[0] = result.row[0];
    out->row[1] = result.row[1];
    out->row[2] = result.row[2];
    out->row[3] = simd_withW(result.row[3], 1.0f);
}
