#include "common.h"

struct Frame {
    u8 pad[0x40];
    s128 pos;
};

extern "C" s128 func_00235940(s32, s128);

extern "C" s128 func_0019EDF4(u8 *self)
{
    Frame *frame = *(Frame **)(self + 0x20);
    return func_00235940(*(s32 *)(self + 0x6B0), frame->pos);
}
