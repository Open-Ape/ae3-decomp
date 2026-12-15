#include "common.h"

typedef struct {
    u8 pad0[0x40];
    s32 unk40;
    u8 pad1[0x2C];
    s32 unk70;
    s32 unk74;
    s32 unk78;
} S_00237180;

extern S_00237180 D_00649910;

void func_00237180(void)
{
    s32 two = 2;
    s32 one = 1;
    if (D_00649910.unk40 != two) {
        D_00649910.unk40 = two;
        if (D_00649910.unk78 == 0) {
            D_00649910.unk78 = one;
        } else {
            D_00649910.unk70 = one;
        }
    }
}
