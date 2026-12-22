#include "common.h"

extern u8 *D_00649DC0;

s32 func_00284178(void)
{
#ifdef VERSION_SCPS_15096
    u64 v = *(u64 *)(D_00649DC0 + 0x360);
#else
    u64 v = *(u64 *)(D_00649DC0 + 0x370);
#endif
    s32 r;

    r = 0;
    if (v != 0) {
        u64 bit = v & 1;
        /* matching device: keep the separate byte extension after extracting the flag. */
        __asm__("" : "+r"(bit));
        r = (u8)bit;
    }
    return r;
}
