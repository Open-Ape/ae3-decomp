#include "common.h"

typedef struct {
    s32 a0;
    s32 a4;
    s32 a8;
    s32 aC;
    s32 a10;
} S_003682C4;

extern S_003682C4 *D_006981AC;
extern char D_00714F58[];
extern char D_00714F60[];
extern char D_00714F68[];
extern char D_00714F70[];
s32 func_00362A4C(char *, s32);
void func_0036825C(s32);

void func_003682C4(void) {
    D_006981AC->a4 = func_00362A4C(D_00714F58, 1);
    D_006981AC->a8 = func_00362A4C(D_00714F60, 1);
    D_006981AC->aC = func_00362A4C(D_00714F68, 1);
    D_006981AC->a10 = func_00362A4C(D_00714F70, 1);
    func_0036825C(0);
    /* matching device: keep the last call from becoming a tail jump. */
    __asm__ volatile ("");
}
