#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

register v4sf vz asm("vf0");
extern "C" {

void func_005D14EC(v4sf *p)
{
    p[0] = vz;
    p[1] = vz;
    *(int *)(p + 2) = 0;
}
}
