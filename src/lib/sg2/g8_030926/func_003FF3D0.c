#include "common.h"

typedef struct {
    s32 flags;
    u8 pad04[8];
    s32 owner;
    u8 pad10[4];
    s32 channel;
    u8 pad18[0xC];
    s32 note;
    u8 pad28[0xC0];
} Voice;

s32 DIntr(void);
s32 func_0043FBF0(void);
s32 func_00400848(s32);
s32 func_00400900(s32);
Voice *func_00400920(s32);
extern Voice D_0074B700[48];
extern struct {
    u8 pad00[0xC];
    s32 handle[48];
} D_0074E280;
s32 D_0072C650[2];

void func_003FF3D0(s32 owner, s32 channel)
{
    s32 enabled = DIntr();
    s32 i;

    for (i = 0; i < 48; i++) {
        if (func_00400900(func_00400848(i))) {
            Voice *voice = &D_0074B700[i];
            if (voice->flags & 2)
                continue;
            if (!(voice->flags & 1))
                continue;
            if (!(voice->flags & 8))
                continue;
            if (voice->owner != owner || voice->channel != channel)
                continue;
            voice->flags = (voice->flags | 2) & ~8;
            D_0072C650[i >= 24] |= i < 24 ? 1 << i : 1 << (i - 24);
        }
    }
    if (enabled)
        func_0043FBF0();
}

void func_003FF530(s32 owner, s32 channel, s32 note)
{
    s32 enabled = DIntr();
    s32 i;

    for (i = 0; i < 48; i++) {
        s32 handle = D_0074E280.handle[i];
        if (func_00400900(handle)) {
            Voice *voice = func_00400920(handle);
            if (voice->flags & 2)
                continue;
            if (!(voice->flags & 1))
                continue;
            if (voice->owner != owner || voice->channel != channel || voice->note != note)
                continue;
            voice->flags = (voice->flags | 2) & ~8;
            D_0072C650[i >= 24] |= i < 24 ? 1 << i : 1 << (i - 24);
        }
    }
    if (enabled)
        func_0043FBF0();
}
