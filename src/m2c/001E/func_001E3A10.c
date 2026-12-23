#include "text_letter.h"

/* Moves the letter. */
void func_001E3A10(TextLetter *self, f32 x, f32 y) {
    self->style.x += x;
    self->style.y += y;
}
