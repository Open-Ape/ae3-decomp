#include "common.h"

struct Frame {
    u8 pad[0x40];
    s128 pos;
};

extern "C" s128 func_00235940(s32, s128);

extern "C" s128 func_0017042C(u8 *self)
{
    Frame *frame = *(Frame **)(self + 0x34);
    return func_00235940(*(s32 *)(self + 0x7E4), frame->pos);
}
