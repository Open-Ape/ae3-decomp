/* matching device: use -mvu0-use-vf1-vf31 for the vector arithmetic. */
#include "common.h"
#include "m2c_macros.h"

typedef float Vec __attribute__((vector_size(16)));
typedef struct { s128 x, y, z, w; } Matrix;
void Matrix_construct(void *);
s128 simd_Vector_make(f32, f32, f32, f32);
u128 simd_normalize(u128);
s128 simd_withW(s128, f32);

/* The first four fields appear to reference objects with a position at +0x40. */
void CarEntitySurface_construct(void **self, void *a, void *b, void *c, void *d)
{
    /* matching device: use the VU constant vector for the reciprocal square root. */
    register Vec zero asm("vf0");
    Matrix basis;
    Vec dir, norm;
    /* matching device: use the loop cursor register. */
    register void **node asm("t6");
    s32 count;

    Matrix_construct(self + 4);
    Vec src = M2C_FIELD(a, Vec *, 0x40);
    dir = M2C_FIELD(b, Vec *, 0x40);
    /* matching device: schedule the third pointer store before the vector subtraction. */
    __asm__("sw %1,%0" : "=m"(self[2]) : "r"(c));

    dir = __builtin_mips5900_vsub(15, dir, src, dir);
    self[3] = d;
    self[0] = a;
    self[1] = b;
    norm = __builtin_mips5900_vmul(15, dir, dir, dir);
    norm = __builtin_mips5900_vaddbc(11, norm, norm, 2, norm);
    norm = __builtin_mips5900_vaddbc(15, norm, norm, 4, norm);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(zero, 8, norm, 1));
    dir = __builtin_mips5900_vmulf(15, dir, inv, dir);
    s128 x = simd_withW((s128)dir, 0.0f);
    s128 y = simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f);
    Vec delta = __builtin_mips5900_vsub(15, M2C_FIELD(self[2], Vec *, 0x40), M2C_FIELD(self[0], Vec *, 0x40), zero);
    s128 z = simd_withW(simd_normalize((u128)delta), 0.0f);
    s128 w = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    M2C_FIELD(self, s128 *, 16) = x;
    M2C_FIELD(self, s128 *, 32) = y;
    M2C_FIELD(self, s128 *, 48) = z;
    M2C_FIELD(self, s128 *, 64) = w;
    /* matching device: retain the local matrix copy. */
    basis.x = x;
    basis.y = y;
    basis.z = z;
    basis.w = w;
    node = self;
    count = 3;
    /* matching device: keep the cursor live at the loop head. */
    __asm__("" : "+r"(node));
    do {
        count--;
        M2C_FIELD(*node, void ***, 0xE0) = self;
        node++;
    } while (count >= 0);
    M2C_FIELD(self, s32 *, 0x50) = 0;
}
