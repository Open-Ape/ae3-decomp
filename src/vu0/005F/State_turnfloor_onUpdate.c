/* matching device: -mvu0-use-vf1-vf31 keeps the rotation axis and sine in VU registers. */
#include "m2c_ee_packed.h"
#include "m2c_macros.h"

typedef float Vec __attribute__((vector_size(16)));
typedef struct { s128 x, y, z, w; } Matrix;

f32 fastSin(f32);
f32 fastCos(f32);
s128 simd_withW(s128, f32);
void Matrix_construct(Matrix *);
Matrix *Matrix_fromQuaternion(Matrix *, Vec);

static inline f32 laneY(s128 v)
{
    /* matching device: use f1 for the extracted Y word. */
    register f32 y asm("$f1");
    /* matching device: copy the rotated Y word to a scalar. */
    __asm__("sll %0,%1,0" : "=r"(y) : "0"(m2c_ee_prot3w(v)));
    return y;
}

void State_turnfloor_onUpdate(void *self)
{
    Matrix copy, local;
    void *owner = M2C_FIELD(self, void **, 0x14);
    f32 angle = M2C_FIELD(self, f32 *, 0x40) + laneY(M2C_FIELD(owner, s128 *, 0x170));
    s128 axis = m2c_ee_vec4_bits(0.0f, 1.0f, 0.0f, 0.0f);
    M2C_FIELD(self, f32 *, 0x40) = angle;
    f32 scale = 0.031415924f;
    f32 half = angle * scale * 0.5f;
    /* matching device: multiply by the X lane of the promoted sine in vf1. */
    register Vec sine asm("vf1") = __builtin_mips5900_vpromotef(fastSin(half));
    Vec scaled = __builtin_mips5900_vmulbc(15, (Vec)axis, sine, 1, sine);
    s128 rotation = simd_withW((s128)scaled, fastCos(half));
    Matrix_construct(&local);
    const Matrix *result = Matrix_fromQuaternion(&local, (Vec)rotation);
    copy = *result;
    M2C_FIELD(owner, Matrix *, 0x6D0) = copy;
}
