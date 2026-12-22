#include "common.h"

/* Size as in func_0010D748.cpp. */
struct SoundPlayer { u8 data[0x80]; };

extern "C" {
extern s8 D_0072DC30;
extern SoundPlayer D_0072DC40;
extern u8 D_00698E48[];
void func_0010D530(SoundPlayer *);
void func_0010C488();
s32 atexit(void (*)());
s32 func_0036F508(void *, s32, s32);
}

/* Picks one of up to five sound players at random. `silent` is the number of extra chances of getting the silent
   player instead. */
extern "C" SoundPlayer *func_00107118(s32 silent, SoundPlayer *a, SoundPlayer *b, SoundPlayer *c, SoundPlayer *d,
                                      SoundPlayer *e)
{
    /* The silent player is a function-local static, built on first use (guard D_0072DC30, cleanup func_0010C488).
       The guard is written out because neither name has a mangled symbol yet. */
    if (!D_0072DC30) {
        func_0010D530(&D_0072DC40);
        D_0072DC30 = 1;
        atexit(func_0010C488);
    }

    SoundPlayer *players[5] = { a, b, c, d, e };
    s32 count = 0;
    for (; count < 5; count++) {
        if (!players[count])
            break;
    }
    s32 pick = func_0036F508(D_00698E48, 0, count + silent);
    if (pick >= count)
        return &D_0072DC40;
    return players[pick];
}
