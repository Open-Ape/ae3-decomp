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

void func_00277E6C(Matrix *, void *, const void *);
u128 func_00468E24(Vec *, u128);
void func_00441F40(void *);
void func_0015E104(Matrix *, u128, u128);
void *func_001652A8(u16 *);
s128 func_0044C3C8(s128, f32);

void func_00569594(Action *self)
{
    Matrix joint, result;
    u128 origin, direction;
    Matrix *out;
    /* matching device: use the VU0 constant register with -mvu0-use-vf1-vf31. */
    register Vec unit asm("vf0");

    /* matching device: build the z axis in vf1. The masks define xyw and then z. */
    register Vec axis asm("vf1") = unit;
    func_00277E6C(&joint, self->actor->model, self->params + 0xA0);
    origin = func_00468E24(joint.vec, (u128)unit);
    axis = __builtin_mips5900_vsub(11, unit, unit, axis);
    axis = __builtin_mips5900_vaddbc(4, unit, unit, 8, axis);
    direction = func_00468E24(joint.vec, (u128)axis);
    self->direction = direction;
    self->origin = origin;

    func_00441F40(&result);
    func_0015E104(&result, direction, origin);
    out = func_001652A8(self->transform);
    out->row[0] = result.row[0];
    out->row[1] = result.row[1];
    out->row[2] = result.row[2];
    out->row[3] = func_0044C3C8(result.row[3], 1.0f);
}
