#include "common.h"

s32 _sceCd_scmd_prechk(s32);
s32 sceSifWriteBackDCache(void *, s32);
s32 sceSifCallRpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);
s32 SignalSema(s32);

extern s32 D_0069BB40;
extern u8 D_0069B700[];
extern u8 D_0069C080[];
extern s32 D_0069C0A8;
extern s32 D_0069C0AC;
extern s32 D_0069C0B0;
extern s32 D_0069A52C;

s32 sceCdMmode(s32 media) {
    s32 *p = &D_0069BB40;
    s32 ret;

    if (_sceCd_scmd_prechk(0x22) == 0) {
        return 0;
    }
    *p = media;
    sceSifWriteBackDCache(p, 4);
    if (sceSifCallRpc(D_0069C080, D_0069C0A8, 0, p, D_0069C0AC, D_0069B700, D_0069C0B0, 0, 0) < 0) {
        SignalSema(D_0069A52C);
        return 0;
    }
    ret = *(s32 *)((u32)D_0069B700 | 0x20000000);
    SignalSema(D_0069A52C);
    return ret;
}
