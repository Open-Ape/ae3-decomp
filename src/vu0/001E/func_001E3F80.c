#include "text_panel.h"

typedef float v4sf __attribute__((vector_size(16)));
register v4sf vz asm("vf0");

s32 func_0037052C(s32);
s32 func_003704E8(s32);
v4sf func_001E39C4(s32);

/* The place of the last letter, or zero without one. */
v4sf func_001E3F80(TextLabel *self) {
    v4sf r;
    if ((u8)func_0037052C(self->panel->lastLetter)) {
        r = func_001E39C4(func_003704E8(self->panel->lastLetter));
    } else {
        r = vz;
    }
    return r;
}
