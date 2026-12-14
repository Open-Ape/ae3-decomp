#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
extern "C" float func_004748AC(Vec, Vec);

extern "C" int func_0038A57C(Vec *p) {
    Vec delta = __builtin_mips5900_vsub(15, p[6], p[8], delta);
    return __builtin_sqrtf(func_004748AC(delta, delta)) <= 1e-05f;
}
