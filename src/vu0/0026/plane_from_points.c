#include "m2c_ee_packed.h"
typedef float Vec __attribute__((vector_size(16)));

static inline Vec sum_xyz(Vec v) {
    v = __builtin_mips5900_vaddbc(11, v, v, 2, v);
    return __builtin_mips5900_vaddbc(15, v, v, 4, v);
}

