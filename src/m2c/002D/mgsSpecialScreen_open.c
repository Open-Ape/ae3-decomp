#include "common.h"

typedef struct {
    u8 pad0[0xE0];
    s16 unkE0;
    u8 pad1[0x2];
    s32 unkE4;
    u8 pad2[0x18];
    s32 unk100;
} S_002D3DA4;

extern S_002D3DA4 *D_00693CDC;

void screenFade_fromBlack(f32);

/* Opens the screen with results and extras; it appears from black within 0.3 seconds. */
void mgsSpecialScreen_open(void)
{
    D_00693CDC->unkE4 = 0;
    D_00693CDC->unkE0 = 0;
    D_00693CDC->unk100 = 0;
    screenFade_fromBlack(0.3f);
}
