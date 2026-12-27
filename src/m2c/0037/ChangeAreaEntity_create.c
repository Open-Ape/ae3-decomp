/* Allocates an object and constructs it with copies of the four names. */
#include "common.h"
typedef struct { s128 a, b; } Name;
void *_Znwj(u32);
void ChangeAreaEntity_construct(void *, s32, s32, s32, Name *, Name *, Name *, Name *, u8);

void *ChangeAreaEntity_create(s32 x, s32 y, s32 z, const Name *n1, const Name *n2, const Name *n3, const Name *n4, u8 flag)
{
    Name c1 = *n1;
    Name c2 = *n2;
    Name c3 = *n3;
    Name c4 = *n4;
    void *p = _Znwj(0x210);
    ChangeAreaEntity_construct(p, x, y, z, &c1, &c2, &c3, &c4, flag);
    return p;
}
