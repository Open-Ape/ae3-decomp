#include "common.h"

void *_Znwj(u32);
void MGSSnakeEntity_construct(void *, s32, s128, s128);

void *MGSSnakeEntity_create(s32 arg0, s128 arg1, s128 arg2)
{
    void *entry = _Znwj(0x90);
    MGSSnakeEntity_construct(entry, arg0, arg1, arg2);
    return entry;
}
