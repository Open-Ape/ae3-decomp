#include "m2c_ee_packed.h"
typedef float Vec __attribute__((vector_size(16)));

static inline Vec sum_xyz(Vec v) {
    v = __builtin_mips5900_vaddbc(11, v, v, 2, v);
    return __builtin_mips5900_vaddbc(15, v, v, 4, v);
}

static inline float first(Vec v) {
    union {int i; float f;} result;
    __asm__("sll %0,%1,0" : "=&r"(result.i) : "r"((s128)v));
    return result.f;
}

float func_004748AC(Vec a, Vec b) {
    return first(sum_xyz(__builtin_mips5900_vmul(15, a, b, a)));
}
