#include "common.h"

typedef struct {
    u8 stat;
    u8 second;
    u8 minute;
    u8 hour;
    u8 pad;
    u8 day;
    u8 month;
    u8 year;
} sceCdCLOCK;

typedef struct {
    s32 result;
    sceCdCLOCK clock;
} ClockBuf;

extern u8 D_0069C080[];
extern ClockBuf D_0069B700;
extern s32 D_0069A52C;
s32 _sceCd_scmd_prechk(s32);
s32 sceSifCallRpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);
s32 SignalSema(s32);

s32 sceCdReadClock(sceCdCLOCK *rtc) {
    ClockBuf *buf;
    s32 ret;

    if (_sceCd_scmd_prechk(15) == 0) {
        return 0;
    }
    buf = &D_0069B700;
    if (sceSifCallRpc(D_0069C080, 1, 0, 0, 0, buf, 16, 0, 0) < 0) {
        SignalSema(D_0069A52C);
        return 0;
    }
    *rtc = *(sceCdCLOCK *)((u32)&buf->clock | 0x20000000);
    ret = *(s32 *)((u32)buf | 0x20000000);
    SignalSema(D_0069A52C);
    return ret;
}
