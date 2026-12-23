#include "text_panel.h"

typedef int v4si __attribute__((vector_size(16)));

/* matching device: read the low word of a 128-bit value as a float. */
static inline f32 GetX(u128 v)
{
    f32 f;
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

static inline f32 GetY(u128 v)
{
    return GetX((u128)__builtin_mips5900_prot3w((v4si)v));
}

extern "C" void func_004CB8B8(TextPanel *, f32, f32, f32, f32);

/* Moves the letters to the place that the text has been given. */
extern "C" void func_001E7578(TextLabel *self)
{
    TextPanel *panel = self->panel;
#ifndef VERSION_SCPS_15096
    if (panel->placeFrame >= 2)
        return;
#endif
    f32 x = GetX(panel->place);
    f32 y = GetY(panel->place);
    func_004CB8B8(panel, x - panel->style.x, y - panel->style.y, panel->style.offsetX, panel->style.offsetY);
    TextPanel *moved = self->panel;
    moved->placeSumX += x;
    moved->placeSumY += y;
    moved->style.x = x;
    moved->style.y = y;
}
