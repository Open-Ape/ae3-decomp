#include "common.h"

typedef struct Digit {
    s32 ones;
    u8 pad4[0xC];
    s32 tens;
    u8 pad14[0xC];
} Digit;

typedef struct Panel {
    u8 pad[0x1C0];
    Digit digits[1];
} Panel;

extern void Layout_setPictureTextureFrame(void *, s32, f32);

/* Chooses the two digit pictures that tell how often the mini game was finished in one save file; at most 99. */
void mgsSaveScreen_showClearCount(void *obj, Panel *panel, s32 idx, s32 n)
{
    /* step to the digit pair by byte offset */
    Panel *p = (Panel *)((u8 *)panel + idx * sizeof(Digit));
    s32 tens = n / 10;
    s32 ones = n % 10;

    if (n >= 100) {
        ones = 9;
        tens = 9;
    }
    Layout_setPictureTextureFrame(obj, p->digits[0].ones, ones);
    Layout_setPictureTextureFrame(obj, p->digits[0].tens, tens);
}
