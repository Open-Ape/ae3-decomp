#include "common.h"

extern s32 D_00746EF0[48];
s32 D_0072C60C;

s32 Sg2StreamVoice_init(s32);

void Sg2ExSt_init(void) {
    s32 *p = D_00746EF0;
    s32 i;

    for (i = 47; i >= 0; i--) {
        *p++ = 0;
    }
    Sg2StreamVoice_init(0);
    D_0072C60C = 1;
}
