#include "text_letter.h"

/* Takes the color of the letter apart. The Japanese version has the whole register, the later ones have lost Q. */
#ifdef VERSION_SCPS_15096
void func_001E39D4(TextLetter *self)
{
    Color color = self->style.color;
    self->style.red = color & 0xFF;
    self->style.green = (color >> 8) & 0xFF;
    self->style.blue = (color >> 16) & 0xFF;
    /* matching device: keep the 64-bit store before the low-word reload. */
    *(volatile Color *)&self->style.alpha = (color >> 24) & 0xFF;
    self->style.q = color >> 32;
    self->style.fadeInLimit = *(volatile u32 *)&self->style.alpha;
}
#else
void func_001E39D4(TextLetter *self)
{
    Color color = self->style.color;
    u32 alpha;
    u8 red;

    self->style.q = 0x80;
    red = color & 0xFF;
    alpha = color >> 24;
    self->style.alpha = alpha;
    self->style.green = (color >> 8) & 0xFF;
    self->style.blue = (color >> 16) & 0xFF;
    self->style.fadeInLimit = alpha;
    self->style.red = red;
}
#endif
