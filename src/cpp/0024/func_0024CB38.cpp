#include "common.h"

typedef struct {
    u8 pad0[8];
    s32 state;
    u8 padC[0x24];
    s32 handle;
    u8 pad34[0x2C];
    s32 x60;
    s32 x64;
    u8 pad68[0x14];
    bool ready;
    u8 pad7D[3];
    f32 volume;
    s32 loop;
} Stream;

extern "C" {
extern s32 Sg2ExStAdpcmPlay(s32);
extern void func_003F7590(s32, s32);
extern void func_003F7150(s32, s32);

s32 func_0024CB38(Stream *s)
{
    if (s->state != 7)
        return 0;
    if (!s->ready)
        return 0;
    if (Sg2ExStAdpcmPlay(s->handle) == 0) {
        func_003F7590(s->handle, 100);
        func_003F7150(s->handle, (s32)(s->volume * 100.0f));
        s->x64 = 0;
        s->x60 = 0;
        s->state = s->loop ? 8 : 9;
        return 1;
    } else {
        return 0;
    }
}
}
