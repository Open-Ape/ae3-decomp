#include "common.h"

extern u8 D_006B5610[];

void func_005E44FC(u8 *p,u8 flag,int n)
{
    *(void **)p=D_006B5610; p[4]=flag; ((int *)p)[3]=9;((int *)p)[2]=9; ((int *)p)[4]=0;p[20]=flag;((int *)p)[6]=n;
}
