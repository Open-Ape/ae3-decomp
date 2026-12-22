#include "common.h"

extern s8 D_0072D3F0;
extern s32 D_00772584;

u32 func_002384A8(void) {
    if (D_0072D3F0 == 0) {
        D_0072D3F0 = 1;
        D_00772584 = -1;
    }
    return (u32) ~D_00772584 >> 0x1F;
}
