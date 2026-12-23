#include "text_letter.h"

extern const f32 D_006DB798;

/* Puts the letter at a place. The value of D_006DB798 stands for "as it is". */
void func_001E34E8(TextLetter *self, f32 x, f32 y) {
    if (x != D_006DB798)
        self->style.x = x;
    if (y != D_006DB798)
        self->style.y = y;
}
