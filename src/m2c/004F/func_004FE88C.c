#include "common.h"

extern u8 D_006AEC78[];

void func_004FE88C(u8 *p,int a,int b,u8 flag,int c)
{
    *(void **)p=D_006AEC78; ((int *)p)[1]=a; ((int *)p)[2]=b; ((int *)p)[3]=c; p[16]=flag;p[17]=flag;
}
