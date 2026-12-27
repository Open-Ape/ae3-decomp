/* matching device: folder flags -Os -G0 -mvu0-use-vf1-vf31 preserve the EE instruction order. */
#include "common.h"
#include "m2c_macros.h"

typedef float Vec __attribute__((vector_size(16)));

/* matching device: extract the low word from a vector. */
static inline f32 GetX(Vec v) {
    f32 result;
    /* matching device: transfer the dot product through t6. */
    register Vec saved asm("t6") = v;
    /* matching device: extract the low lane without a conversion. */
    __asm__("sll %0,%1,0" : "=r"(result) : "r"(saved));
    return result;
}

static inline Vec Dot(Vec a, Vec b) {
    Vec v = __builtin_mips5900_vmul(15, a, b, a);
    v = __builtin_mips5900_vaddbc(11, v, v, 2, v);
    return __builtin_mips5900_vaddbc(15, v, v, 4, v);
}

static inline Vec Add(Vec a, Vec b) {
    return __builtin_mips5900_vadd(15, a, b, a);
}

/* Pushes the body at a point in the world; only the share that points along the line to its center counts, the rest
 * needs RigidBody_addTorqueAt. */
void RigidBody_addForceAt(void *self, Vec vec, Vec target) {
    extern const f32 D_0071F884;
    /* matching device: materialize the threshold address in t7. */
    register const f32 *ptr asm("t7") = &D_0071F884;
    /* matching device: load the threshold through its address. */
    asm("" : "+r"(ptr));
    f32 eps = *ptr;
    Vec a = target;
    Vec b = M2C_FIELD(self, Vec *, 0x10);
    Vec diff = __builtin_mips5900_vsub(15, a, b, a);
    Vec square = Dot(diff, diff);
    Vec product = Dot(vec, diff);

    /* matching device: extract the denominator into the same low word register. */
    register Vec packed asm("t6") = square;
    /* matching device: write the low word back into t6. */
    register f32 low asm("t6");
    /* matching device: extract the low lane without a conversion. */
    __asm__("sll %0,%1,0" : "=r"(low) : "r"(packed));
    f32 denom = low;

    if (denom < eps) {
        M2C_FIELD(self, Vec *, 0xE0) = Add(M2C_FIELD(self, Vec *, 0xE0), vec);
    } else {
        Vec projected = __builtin_mips5900_vmulf(15, diff, GetX(product) / denom, diff);
        M2C_FIELD(self, Vec *, 0xE0) = Add(M2C_FIELD(self, Vec *, 0xE0), projected);
    }
}
