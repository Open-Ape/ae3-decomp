#include "common.h"
#include "m2c_macros.h"

extern s32 D_0063D57C;
extern s32 D_0063D580;

void func_00164DC8(M2C_UNK ***arg0, s32 arg1) {
    s32 i;

    if (arg1 < 0) {
        for (i = 0; i < 0x80; i++) {
            func_00164CEC(arg0, (u16)i);
        }
        D_0063D57C = 0;
        D_0063D580 = 0;
    } else {
        for (i = 0; i < 0x80; i++) {
            if (func_00164C7C(arg0, (u16)i) != NULL &&
                M2C_FIELD(M2C_FIELD(func_00164C7C(arg0, (u16)i), void **, 0x11C), s32 *, 0xF4) == arg1) {
                func_00164CEC(arg0, (u16)i);
            }
        }
    }
}
