#include "text_panel.h"

char *func_001E1FE4(s32, const char *);
/* matching device: the result is not used here. */
void strcpy(char *, const char *);
s32 strlen(const char *);
extern const char D_006DB880[];

/* Keeps a copy of a text for source 2. */
void func_001E4CF4(TextLabel *self, const char *text) {
    TextPanel *panel = self->panel;

    panel->given = func_001E1FE4(strlen(text) + 4, D_006DB880);
    strcpy(self->panel->given, text);
}
