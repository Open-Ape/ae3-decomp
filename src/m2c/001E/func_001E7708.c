#include "text_panel.h"

typedef int v4si __attribute__((vector_size(16)));
s32 func_001E3EC4(TextStyle *);

/* matching device: low word of a quadword (sll x,x,0) */
static inline f32 lowWord(v4si v) { f32 x; __asm__("sll %0,%1,0" : "=r"(x) : "r"(v)); return x; }

/* Sets the scale of the letters. A style with a name keeps its own. */
void func_001E7708(TextLabel *self, v4si size) {
    if (func_001E3EC4(&self->panel->style) == 0) {
        TextPanel *panel = self->panel;
        f32 y = lowWord(__builtin_mips5900_prot3w(size));
        f32 x = lowWord(size);
        panel->style.sizeX = x;
        panel->style.sizeY = y;
    }
}
