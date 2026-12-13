#include "common.h"

void *_Znwj(u32);
void func_0054ED90(void *, s32, s128, s128);

void *func_002D2E58(s32 arg0, s128 arg1, s128 arg2)
{
    void *entry = _Znwj(0x90);
    func_0054ED90(entry, arg0, arg1, arg2);
    return entry;
}
