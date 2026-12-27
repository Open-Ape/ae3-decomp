#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
extern "C" float Vector_dot(Vec, Vec);

struct Pair { Vec *a, *b; float value; };
/* Stores the present distance between two corner points of the monkey car; called once for each link when the car is
 * built. */
extern "C" void CarEntityLink_measureLength(Pair *p) {
    Vec delta = __builtin_mips5900_vsub(15, p->a[4], p->b[4], delta);
    p->value = __builtin_sqrtf(Vector_dot(delta, delta));
}
