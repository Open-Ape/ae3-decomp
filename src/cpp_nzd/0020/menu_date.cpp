#include "date_sprites.h"

/* matching device: -mno-check-zero-division for the nonzero digit divisors. */
extern "C" void func_00202488(Menu *self, f32 x, f32 y)
{
#ifdef VERSION_SCPS_15096
    /* matching device: retain the label in s2 while allocating the sprite. */
    register s32 label asm("s2") = func_00288684(4, "menu_date");
    asm("" : "+r"(label));
#else
    s32 label = func_00288684(4, "menu_date");
#endif
    draw<4>(label, x, y, -1);
    x += 0.15234375f;
    drawDate<4>(self, x, y);
}
