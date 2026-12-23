#include "common.h"

extern s32 D_0069A524;
extern s32 D_0069A548;
s32 DIntr(void);
s32 EIntr(void);
void *sceSifAddCmdHandler(u32 cmd, void (*fn)(void *, void *), void *data);
void _sceCd_Poff_Intr(void *, void *);

s32 PowerOffCB(void) {
    s32 s;
    D_0069A524 = 1;
    s = DIntr();
    sceSifAddCmdHandler(0x80000012, _sceCd_Poff_Intr, 0);
    if (s) {
        EIntr();
    }
    D_0069A524 = 0;
    D_0069A548 = 1;
    return 1;
}
