/* matching device: -fno-schedule-insns for instruction selection and scheduling */
#include "common.h"
extern "C" int func_0029157C();
extern "C" int D_00649910[];

extern "C" void func_002B6974(u8 *self)
{
    u8 *flags = (u8 *)func_0029157C();
    if (flags[2]) {
        /* matching device: retain the base for the offset load */
        int *base = D_00649910;
        asm("" : "+r"(base));
        *(int *)(self + 0x1FC) = base[3];
    }
}
