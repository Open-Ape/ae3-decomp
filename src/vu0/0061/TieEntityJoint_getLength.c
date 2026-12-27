#include "common.h"

#include "m2c_ee_packed.h"
typedef float Vec __attribute__((vector_size(16)));
float Vector_dot(Vec, Vec);

static inline Vec point(s128 q) {
    return (Vec)m2c_ee_pcpyld(m2c_ee_prot3w(m2c_ee_ppacw_bits(0x3F800000, q)), q);
}

/* Distance from this joint to the following one in world units; gives the size of its sphere for hits. */
float TieEntityJoint_getLength(void *self) {
    Vec a = point(*(s128 *)(self + 0x10));
    Vec b = point(*(s128 *)(*(void **)(self + 4) + 0x10));
    Vec d = __builtin_mips5900_vsub(15, a, b, d);
    return __builtin_sqrtf(Vector_dot(d, d));
}
