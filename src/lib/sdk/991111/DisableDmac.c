#include "common.h"

s32 DIntr(void);
s32 EIntr(void);
s32 _DisableDmac(s32 a);

s32 DisableDmac(s32 a)
{
    u32 status;
    s32 ret;

    __asm__ volatile("mfc0 %0, $12" : "=r"(status));
    status &= 0x10000;
    if (status) {
        DIntr();
    }
    ret = _DisableDmac(a);
    __asm__ volatile("sync.l");
    if (status) {
        EIntr();
    }
    return ret;
}
