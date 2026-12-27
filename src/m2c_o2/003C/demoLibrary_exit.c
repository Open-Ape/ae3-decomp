#include "common.h"

extern char D_00722080[];
extern char **D_0072D598;
extern s32 D_0072D59C;
s32 LoadExecPS2(const char *, s32, char **);

/* Switches the picture off and goes back to the launcher of the demo disc, with one digit that probably tells it why
 * the game ended. */
void demoLibrary_exit(s32 arg0) {
    *(volatile u64 *)0x120000E0 = 0;
    *(volatile u64 *)0x12000000 = 0;
    if (D_0072D59C >= 9) {
        D_0072D598[9][0] = arg0 + 0x30;
        D_0072D598[9][1] = 0;
    }
    LoadExecPS2(D_00722080, D_0072D59C, D_0072D598);
}
