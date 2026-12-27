#include "common.h"



void PlayerBody_stopBlinking(void **p)
{
    f32 *q=*(f32 **)((u8 *)p[185]+4); q[7]=q[6]=q[5]=0.0f;
}
