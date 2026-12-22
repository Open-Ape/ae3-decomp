#include "common.h"

void func_001F7A90();
void func_001F7B18();
void func_0025B208();
s32 func_00370660(f32);
s32 sceCdReadClock(void *);
void sceScfGetLocalTimefromRTC(void *);

static inline s32 DecodeBcd(u8 v)
{
    return ((v >> 4) * 10 + (v & 15));
}

void func_004D0AC4(s32 arg0, s32 arg1) {
    u8 sp[0x10] __attribute__((aligned(16)));
    s32 temp_s1;

    temp_s1 = arg0 + 0x310;
    if (sceCdReadClock(sp) != 0) {
#ifndef VERSION_SCPS_15096
        sceScfGetLocalTimefromRTC(sp);
#endif
        s32 year = DecodeBcd(sp[7]);
        s32 month = DecodeBcd(sp[6]);
        s32 day = DecodeBcd(sp[5]);
        func_001F7A90(temp_s1, year + 2000, month, day);
        s32 hour = DecodeBcd(sp[3]);
        s32 minute = DecodeBcd(sp[2]);
        s32 second = DecodeBcd(sp[1]);
        func_001F7B18(temp_s1, hour, minute, second);
    }
    if (arg1 != 0) {
        func_0025B208(arg1, 0x80000001, func_00370660(1.0f));
    }
}
