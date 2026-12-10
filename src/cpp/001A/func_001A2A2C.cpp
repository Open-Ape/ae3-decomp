#include "common.h"
#include "placeholder.h"
#include "mmi.h"

extern s128 D_006D3330;
extern s128 D_006D3340;

extern "C" s32 func_001A2A2C(u8 *arg0, s32 arg1, s32 arg2, s128 arg3, u8 *arg4) {
    if (EQ128(arg3, D_006D3330) != 0) {
        FIELD(arg4, s128, 0) = (s128) FIELD(arg0, s128, 0x20);
        FIELD(arg4, s128, 0x10) = (s128) FIELD(arg0, s128, 0x30);
        FIELD(arg4, s128, 0x20) = (s128) FIELD(arg0, s128, 0x40);
        FIELD(arg4, s128, 0x30) = (s128) FIELD(arg0, s128, 0x50);
        return 1;
    }
    return EQ128(arg3, D_006D3340) != 0;
}
