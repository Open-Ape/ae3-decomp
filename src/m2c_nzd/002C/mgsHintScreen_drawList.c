#include "common.h"

void Layout_setFlags(void *, s32);
void Layout_clearPictureFlags(void *, s32, u32);
void Layout_setPictureTextureFrame(void *, s32, f32);

/* Shows the open list of hints with six of 18 entries; the arrows tell whether there are more above or below. */
s32 mgsHintScreen_drawList(void *group, u8 *self, s32 start, s32 limit)
{
    s32 *slot = (s32 *)(self + 0x20);
    /* matching device: reserve s1 for the slot index. */
    register s32 i asm("s1") = 0;
    do {
        /* matching device: -mno-check-zero-division omits the division trap. */
        s32 index = (start + i) % 18;
        f32 time;
        if (index < limit)
            time = (f32)index;
        else {
            time = 18.0f;
            /* matching device: keep the fallback time in the out-of-line branch. */
            __asm__ volatile("" ::: "memory");
        }
        /* matching device: schedule the counter update with the call. */
        __asm__ volatile("");
        ++i;
        Layout_setPictureTextureFrame(group, *slot, time);
        slot += 4;
    } while (i < 6);
    Layout_setFlags(group, 8);
    if (start == 0)
        Layout_clearPictureFlags(group, *(s32 *)(self + 0x80), 8);
    else if (start == 12)
        Layout_clearPictureFlags(group, *(s32 *)(self + 0x90), 8);
    return 0;
}
