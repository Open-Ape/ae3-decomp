#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

register v4sf vz asm("vf0");
extern "C" {
extern u8 OrderWait_vtable[];
void *_Znwj(unsigned);
/* Makes the order that waits a number of seconds. */
int *OrderWait_create(f32 x)
{
    int *p = (int *)_Znwj(80);
    ((v4sf *)p)[1] = vz;
    ((v4sf *)p)[2] = vz;
    p[12] = 0;
    p[16] = 0;
    *(void **)p = OrderWait_vtable;
    ((f32 *)p)[17] = x;
    return p;
}
}
