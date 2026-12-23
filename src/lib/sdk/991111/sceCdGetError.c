#include "common.h"

extern u8 D_0069C080[];
extern u8 D_0069B700[];
extern s32 D_0069A52C;

s32 _sceCd_scmd_prechk(s32);
s32 sceSifCallRpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);
s32 SignalSema(s32);

s32 sceCdGetError(void)
{
    s32 ret;

    if (_sceCd_scmd_prechk(3) == 0) {
        return -1;
    }
    if (sceSifCallRpc(D_0069C080, 4, 0, 0, 0, D_0069B700, 4, 0, 0) < 0) {
        SignalSema(D_0069A52C);
        return -1;
    }
    ret = *(s32 *)((u32)D_0069B700 | 0x20000000);
    SignalSema(D_0069A52C);
    return ret;
}
