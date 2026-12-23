#include "text_panel.h"

extern const char D_006DB930[];
u32 strlen(const char *);
void *func_001E1FA4(s32, const char *);
void func_001F12B0(char *, s32, u16 *, s32);

/* Turns the text of source 2 into letters of 16 bits. */
void func_001E5C74(TextLabel *self) {
    s32 length = strlen(self->panel->given);
    s32 size = length * 3;
    self->panel->plain = func_001E1FA4(size, D_006DB930);
    func_001F12B0(self->panel->given, length, self->panel->plain, size);
}
