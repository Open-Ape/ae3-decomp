#include "date_sprites.h"

/* Puts today's date with its label on the result page at the given place, in the order of day, month and year of the
 * language. */
/* matching device: -mno-check-zero-division for the nonzero digit divisors. */
extern "C" void FortuneToday_addDateSprites(Menu *self, f32 x, f32 y)
{
#ifdef VERSION_SCPS_15096
    /* matching device: retain the label in s2 while allocating the sprite. */
    register s32 label asm("s2") = spriteLayers_findTexture(4, "menu_date");
    asm("" : "+r"(label));
#else
    s32 label = spriteLayers_findTexture(4, "menu_date");
#endif
    draw<4>(label, x, y, -1);
    x += 0.15234375f;
    drawDate<4>(self, x, y);
}
