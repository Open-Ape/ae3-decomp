#include "common.h"

s32 func_00403BF0(void *, s32);
extern s32 D_0074E280[];

void func_004007D8(void) {
    s32 *p = D_0074E280;
    s32 i;

    p[0] = 1;
    p[1] = 6;
    p[2] = 0x3F;
    func_00403BF0(p + 0x34, 0xE8);
    for (i = 0; i < 0x30; i++) {
        p[3 + i] = -1;
    }
}
