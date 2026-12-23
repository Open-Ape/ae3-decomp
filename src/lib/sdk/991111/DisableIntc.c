#include "common.h"

extern s32 DIntr(void);
extern s32 EIntr(void);
extern s32 _DisableIntc(s32 a);

s32 DisableIntc(s32 a)
{
    u32 status;
    s32 ret;

    __asm__ volatile("mfc0 %0, $12" : "=r"(status));
    status &= 0x10000;
    if (status) {
        DIntr();
    }
    ret = _DisableIntc(a);
    __asm__ volatile("sync.l");
    if (status) {
        EIntr();
    }
    return ret;
}
