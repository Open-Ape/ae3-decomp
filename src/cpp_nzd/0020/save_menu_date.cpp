#include "date_sprites.h"

/* Puts today's date on the title menu at the given place, in the order of day, month and year of the language. */
/* matching device: -mno-check-zero-division for the nonzero digit divisors. */
extern "C" void FortuneTitle_addDateSprites(SaveMenu *self, f32 x, f32 y)
{
    FortuneDate_setDate(&self->date, self->stamp->date.year, self->stamp->date.month, self->stamp->date.day);
    FortuneDate_setTime(&self->date, self->stamp->hour, self->stamp->minute, self->stamp->second);
    /* matching device: retain the label in s2 while allocating the sprite. */
    register s32 label asm("s2") = spriteLayers_findTexture(5, "menu_date");
    asm("" : "+r"(label));
    draw<5>(label, x, y, -1);
    x += 0.15234375f;
#ifndef VERSION_SCPS_15096
    sceScfGetDateNotation();
#endif
    drawDate<5>(self, x, y);
}
