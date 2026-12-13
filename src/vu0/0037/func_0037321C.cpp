#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

register v4sf vz asm("vf0");
extern "C" {
extern u8 D_006B4B20[];
void *_Znwj(unsigned);
int *func_0037321C(f32 x)
{
    int *p = (int *)_Znwj(80);
    ((v4sf *)p)[1] = vz;
    ((v4sf *)p)[2] = vz;
    p[12] = 0;
    p[16] = 0;
    *(void **)p = D_006B4B20;
    ((f32 *)p)[17] = x;
    return p;
}
}
