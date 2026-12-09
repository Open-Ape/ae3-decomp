#include "common.h"
#include "placeholder.h"

extern "C" void func_001EDFBC(void* arg0, s32 arg1)
{
    FIELD(FIELD(arg0, void*, 0x4), u8, 0x4) = arg1;
}
