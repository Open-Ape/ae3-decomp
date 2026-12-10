#include "common.h"
#include "placeholder.h"

extern "C" void func_001E7484(void* arg0, s32 arg1)
{
    FIELD(FIELD(arg0, void*, 0x18), u8, 0x21) = arg1;
}
