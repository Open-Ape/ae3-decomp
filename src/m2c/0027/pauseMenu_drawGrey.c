#include "common.h"

typedef struct { u8 pad[0x2C]; s32 h2C; } G;
extern G *renderContexts;
s32 screen_isPictureDropped(void);
/* matching device: the second value is passed with 32 bits here; the definition takes 64. */
void drawIndexedPicture(s32, u32, u64, u64, s32);
void softenScreen_draw(s32);

void pauseMenu_drawGrey(s32 n)
{
    s32 r = screen_isPictureDropped();
    u32 w = (u32)n * 8;

    /* matching device: preserve the clamped width. */
    register s32 m asm("a2") = 128;
    if (w <= 128) m = w;
    /* matching device: constrain the lifetime of m. */
    __asm__("" : "+r"(m));
    /* matching device: reuse a2 for the packed width. */
    register u64 q asm("a2") = ((u64)(s64)m << 32) | 100;
    s32 x = 0x31001;
    s32 y = 0x80704040;
    /* matching device: place the last argument in t0 before the conditional call. */
    register s32 z asm("t0") = 0;

    if (r == 0) {
        drawIndexedPicture(renderContexts->h2C, x, q, y, z);
        softenScreen_draw(n);
    }
}
