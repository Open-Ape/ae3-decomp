#include "common.h"

extern u8 D_006A8A68[];

void func_005BA110(u8 *p,int a,int b,f32 x)
{
    *(void **)p=D_006A8A68;p[4]=a;((f32 *)p)[4]=x;((int *)p)[2]=((int *)p)[3]=b;
}
