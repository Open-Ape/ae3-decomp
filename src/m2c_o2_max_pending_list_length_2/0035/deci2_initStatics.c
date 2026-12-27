#include "common.h"

void clearBytes(void *, u32);
extern u8 D_00742308[0x120] __attribute__((aligned(4)));

/* Creates the static objects of this file at the start of the program: the cleared data of the link to the development
 * computer. */
/* matching device: limit the pending list to two entries at -O2 for the reset stores. */
void deci2_initStatics(s32 arg0, s32 arg1)
{
    if (((arg1 ^ 0xFFFF) | (arg0 ^ 1)) == 0) {
        u8 *state = D_00742308;
        *(s32 *)(state + 4) = 0;
        *(s32 *)(state + 0x14) = 0;
        /* matching device: keep the zero store and the subsequent reload distinct. */
        *(volatile s32 *)(state + 0xC) = 0;
        *(s32 *)(state + 0x10) = 0;
        {
            s32 value = *(s32 *)(state + 0xC);
            /* matching device: stage the loaded word before copying it. */
            __asm__("" : "+r"(value));
            *(s32 *)(state + 8) = value;
        }
        *(s32 *)(state + 0x18) = 0;
        D_00742308[0] = 0;
        clearBytes(state + 0x1C, 0x100);
        *(s32 *)(state + 0x11C) = 0;
    }
}
