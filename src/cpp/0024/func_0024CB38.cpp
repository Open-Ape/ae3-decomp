#include "common.h"

typedef struct {
    u8 pad0[8];
    s32 state;
#ifdef VERSION_SCPS_15096
    u8 padC[0x18];
    s32 handle;
    u8 pad28[0x2C];
    s32 x54;
    u8 pad58[0x14];
#else
    u8 padC[0x24];
    s32 handle;
    u8 pad34[0x2C];
    s32 x60;
    s32 x64;
    u8 pad68[0x14];
#endif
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
#ifdef VERSION_SCPS_15096
    if (s->state != 3)
#else
    if (s->state != 7)
#endif
        return 0;
    if (!s->ready)
        return 0;
    if (Sg2ExStAdpcmPlay(s->handle) == 0) {
        func_003F7590(s->handle, 100);
        func_003F7150(s->handle, (s32)(s->volume * 100.0f));
#ifdef VERSION_SCPS_15096
        s->x54 = 0;
        s->state = s->loop ? 4 : 5;
#else
        s->x64 = 0;
        s->x60 = 0;
        s->state = s->loop ? 8 : 9;
#endif
        return 1;
    } else {
        return 0;
    }
}
}
