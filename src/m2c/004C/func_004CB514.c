#include "text_panel.h"

void func_001E34E8(s32, f32, f32);
void func_001E3510(s32, int);
s32 func_003704E8(s32);
s32 func_0037052C(s32);

extern f32 D_006DBBB4;

/* Puts the letters of a reading side by side above the middle of their word. */
void func_004CB514(TextPanel *self) {
    f32 spacing;
    f32 left;
    s32 id;
    s32 *begin;
    s32 object;
    u32 i;

    i = 0;
    spacing = self->style.readingSpacing * 12.0f;
    s32 count = self->reading.last - self->reading.first;
    left = self->wordMiddle - spacing * (f32)count * 0.5f
         + self->style.readingX;
    goto test;
visit:
    {
        u32 off = i * sizeof(*begin);

        id = *(s32 *)((u8 *)begin + off);
        if (func_0037052C(id) & 0xFF) {
            object = func_003704E8(id);

            func_001E34E8(object, left + ((f32)i * spacing), D_006DBBB4);
            func_001E3510(func_003704E8(id), 1);
        }
        i += 1;
    }
test:
    begin = self->reading.first;
    if (i < (u32)(self->reading.last - begin))
        goto visit;
}
