#include "common.h"

void *_Znwj(u32);
void func_0054F7E4(void *, s32, s128, s128);

void *func_002EA4D8(s32 arg0, s128 arg1, s128 arg2)
{
#ifdef VERSION_SCPS_15096
    void *entry = _Znwj(0x800);
#else
    void *entry = _Znwj(0x810);
#endif
    func_0054F7E4(entry, arg0, arg1, arg2);
    return entry;
}
