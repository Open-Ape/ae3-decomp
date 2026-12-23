#include "common.h"

void *_Znwj(u32);
void ConteLauncherEntity_construct(void *, s32, s128, s128, s128);

void *ConteLauncherEntity_create(s32 arg0, s128 arg1, s128 arg2, s128 arg3)
{
    void *entry = _Znwj(0x620);
    ConteLauncherEntity_construct(entry, arg0, arg1, arg2, arg3);
    return entry;
}
