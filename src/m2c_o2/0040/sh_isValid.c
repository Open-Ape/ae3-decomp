#include "common.h"

void Sg2Mem_checkInit(void);
s32 DIntr(void);
void EIntr(void);
s32 sh_getNullHandle(void);
extern s32 D_0074FDC0[];

/* Tells whether a handle still refers to a live block; old handles fail because each new one has another serial number. */
s32 sh_isValid(s32 id)
{
    s32 ret = 0;
    s32 intr;

    Sg2Mem_checkInit();
    intr = DIntr();
    if (id != sh_getNullHandle() && id >= 0) {
        u32 idx = id & 0x3FF;
        if (idx < 0x200) {
            ret = id == D_0074FDC0[idx + 2];
        }
    }
    if (intr) {
        EIntr();
    }
    return ret;
}
