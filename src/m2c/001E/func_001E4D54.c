#include "text_panel.h"

extern u8 D_006DB890[];
char *func_001E1FE4(s32, void *);

/* Keeps a copy of a text for source 4. */
void func_001E4D54(TextLabel *self, u16 *s) {
    s32 n = 0;
    u16 *orig = s;
    /* matching device: preserve the neighboring load and store order. */
    __asm__("" : "+r"(orig));
    u16 *d;
    TextPanel *panel;
    s32 c;
    while (*s++) ++n;
    panel = self->panel;
    panel->given = func_001E1FE4(n * 2 + 8, D_006DB890);
    d = (u16 *)self->panel->given;
    s = orig;
    c = *s;
    while (c != 0) {
        s++;
        *d = c;
        c = *s;
        d++;
    }
    *d = 0;
}
