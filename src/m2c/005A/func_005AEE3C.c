#include "common.h"
typedef struct {int a;f32 x,y;int b;f32 v,z;int flags;u8 rest[76];} Block;extern f32 D_00635488;
void func_005AEE3C(void *unused,u8 *p)
{
    Block *q=(Block*)(p+516);*q=*(Block*)(p+620);q->flags&=~0x25b;q->x=q->v=D_00635488;q->y=D_00635488*1e+01f;q->z=D_00635488*2.0f;
}
