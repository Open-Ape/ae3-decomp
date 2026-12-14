#include "common.h"

#include "m2c_ee_packed.h"
typedef float Vec __attribute__((vector_size(16)));
float func_004748AC(Vec, Vec);

static inline Vec point(s128 q) {
    return (Vec)m2c_ee_pcpyld(m2c_ee_prot3w(m2c_ee_ppacw_bits(0x3F800000, q)), q);
}

float func_00616A6C(void *self) {
    Vec a = point(*(s128 *)(self + 0x10));
    Vec b = point(*(s128 *)(*(void **)(self + 4) + 0x10));
    Vec d = __builtin_mips5900_vsub(15, a, b, d);
    return __builtin_sqrtf(func_004748AC(d, d));
}
