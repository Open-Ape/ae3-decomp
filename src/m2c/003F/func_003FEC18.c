#include "common.h"

/* Sg2 sound engine: set a channel's pair of 16-bit parameters (+0x6C/+0x6E) and forward them as command 2. */
s32 func_003FBCE8(s32, u32, u16, u16);
s32 func_00400900(s32);
u32 func_00400890(s32);
u8 *func_00400920(s32);

void func_003FEC18(s32 arg0, u16 arg1, u16 arg2) {
    u8 *p;

    p = func_00400920(arg0);
    if (func_00400900(arg0) != 0) {
        *(u16 *)(p + 0x6C) = arg1;
        *(u16 *)(p + 0x6E) = arg2;
        func_003FBCE8(2, func_00400890(arg0), arg1, arg2);
    }
}
