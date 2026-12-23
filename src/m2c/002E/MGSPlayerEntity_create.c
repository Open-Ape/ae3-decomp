#include "common.h"

void *_Znwj(u32);
void MGSPlayerEntity_construct(void *, s32, s128, s128);

void *MGSPlayerEntity_create(s32 arg0, s128 arg1, s128 arg2)
{
#ifdef VERSION_SCPS_15096
    void *entry = _Znwj(0x800);
#else
    void *entry = _Znwj(0x810);
#endif
    MGSPlayerEntity_construct(entry, arg0, arg1, arg2);
    return entry;
}
