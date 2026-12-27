/* matching device: -fno-strength-reduce keeps the indexed clear in the inactive branch. */
#include "common.h"
#include "m2c_macros.h"

void Layout_setPictureFlags(s32, s32, s32);
void Layout_setPictureFrame(s32, s32, f32);

/* Shows the pause menu with its four lines and the highlight on the selected one. */
void mgsPauseMenu_drawLines(s32 context, u8 *items, s32 selected)
{
    u8 *item = items;
    u8 *pair = items;
    s32 i = 0;

    do {
        if (i == selected) {
            s32 limit = 13;
            Layout_setPictureFrame(context, M2C_FIELD(item, s32 *, 0xA0), (f32)M2C_FIELD(item, s32 *, 0xA8));
            s32 next = M2C_FIELD(item, s32 *, 0xA8) + 1;
            M2C_FIELD(item, s32 *, 0xA8) = next;
            if (next > limit)
                M2C_FIELD(item, s32 *, 0xA8) = limit;
            Layout_setPictureFlags(context, M2C_FIELD(item, s32 *, 0xA0), 8);
        } else {
            s32 *frame = &M2C_FIELD(items + i * 0x10, s32 *, 0xA8);
            *frame = 0;
        }
        i++;
        Layout_setPictureFlags(context, M2C_FIELD(pair, s32 *, 0x20), 8);
        item += 0x10;
        /* matching device: separate the two argument setups for the paired calls. */
        asm volatile("" ::: "a2");
        Layout_setPictureFlags(context, M2C_FIELD(pair, s32 *, 0x30), 8);
        pair += 0x20;
    } while (i < 4);

    u8 *p = items;
    s32 remaining = 1;
    do {
        remaining--;
        Layout_setPictureFlags(context, M2C_FIELD(p, s32 *, 0), 8);
        Layout_setPictureFlags(context, M2C_FIELD(p, s32 *, 0xE0), 8);
        p += 0x10;
    } while (remaining >= 0);
}
