#include "common.h"
#include "placeholder.h"

extern "C" void func_002AFBB0(void* arg0, s32 arg1)
{
    FIELD(arg0, u8, 0x31) = arg1;
    FIELD(arg0, u8, 0x30) = 1;
}
