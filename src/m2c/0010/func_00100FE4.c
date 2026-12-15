#include "common.h"

extern volatile u32 D_0072D848;
extern u32 D_0072D844;
s32 func_00100F7C(void);

s32 func_00100FE4(void) {
    if ((D_0072D848 & 0xF0000000) == 0x20000000) {
        if (*(volatile u32 *)0x10002010 & 0x8000) {
            D_0072D848 = 0;
            return func_00100F7C();
        }
        *(volatile u32 *)0x10002010 = D_0072D844;
        *(volatile u32 *)0x10002000 = D_0072D848;
    }
    __asm__ volatile("sync");
    __asm__ volatile("ei");
    return 0;
}
