#include "common.h"

s32 sg2_clearMemory(void *, s32);
extern s32 D_0074E280[];

void Sg2SlotHandle_initAll(void) {
    s32 *p = D_0074E280;
    s32 i;

    p[0] = 1;
    p[1] = 6;
    p[2] = 0x3F;
    sg2_clearMemory(p + 0x34, 0xE8);
    for (i = 0; i < 0x30; i++) {
        p[3 + i] = -1;
    }
}
