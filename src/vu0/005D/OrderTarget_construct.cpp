#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

register v4sf vz asm("vf0");
extern "C" {

/* Makes an empty target, the record with position, rotation and model for an order; every order carries one,
 * controllers pass it on, other stage objects pass their own. */
void OrderTarget_construct(v4sf *p)
{
    p[0] = vz;
    p[1] = vz;
    *(int *)(p + 2) = 0;
}
}
