#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
extern "C" float func_004748AC(Vec, Vec);

struct Pair { Vec *a, *b; float value; };
extern "C" void func_003724E4(Pair *p) {
    Vec delta = __builtin_mips5900_vsub(15, p->a[4], p->b[4], delta);
    p->value = __builtin_sqrtf(func_004748AC(delta, delta));
}
