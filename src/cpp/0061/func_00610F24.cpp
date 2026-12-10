#include "common.h"
#include "placeholder.h"
#include "mmi.h"

extern s128 D_0071C8E0;

extern "C" s32 func_00610F24(u8 *arg0, s128 arg1, u8 *arg2) {
    if (EQ128(arg1, D_0071C8E0) != 0) {
        FIELD(arg2, s128, 0) = (s128) FIELD(arg0, s128, 0x240);
        FIELD(arg2, s128, 0x10) = (s128) FIELD(arg0, s128, 0x250);
        FIELD(arg2, s128, 0x20) = (s128) FIELD(arg0, s128, 0x260);
        FIELD(arg2, s128, 0x30) = (s128) FIELD(arg0, s128, 0x270);
        return 1;
    }
    return 0;
}
