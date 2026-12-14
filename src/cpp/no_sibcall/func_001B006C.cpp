#include "common.h"

struct Frame {
    u8 pad[0x40];
    s128 pos;
};

extern "C" s128 func_00235940(s32, s128);

extern "C" s128 func_001B006C(u8 *self)
{
    Frame *frame = *(Frame **)(self + 0x24);
    return func_00235940(*(s32 *)(self + 0x6BC), frame->pos);
}
