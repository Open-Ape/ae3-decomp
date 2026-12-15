#include "common.h"

extern volatile s32 D_0062EBAC;
extern u8 *D_0062EB94;
s32 func_00100DE0(s32);
void func_00100E64(u8 *);

s32 func_00100F7C(void) {
    if (D_0062EBAC >= 0) {
        D_0062EBAC = func_00100DE0(D_0062EBAC);
        if (D_0062EBAC >= 0) {
            func_00100E64(D_0062EB94 + D_0062EBAC * 16);
        }
    }
    __asm__ volatile("sync");
    __asm__ volatile("ei");
    return 0;
}
