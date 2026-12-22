#include "date_sprites.h"

/* matching device: -mno-check-zero-division for the nonzero digit divisors. */
extern "C" void func_001FC0E8(SaveMenu *self, f32 x, f32 y)
{
    func_001F7A90(&self->date, self->stamp->date.year, self->stamp->date.month, self->stamp->date.day);
    func_001F7B18(&self->date, self->stamp->hour, self->stamp->minute, self->stamp->second);
    /* matching device: retain the label in s2 while allocating the sprite. */
    register s32 label asm("s2") = func_00288684(5, "menu_date");
    asm("" : "+r"(label));
    draw<5>(label, x, y, -1);
    x += 0.15234375f;
#ifndef VERSION_SCPS_15096
    sceScfGetDateNotation();
#endif
    drawDate<5>(self, x, y);
}
