#include "text_panel.h"

extern u8 D_0072BFB4;
extern u8 D_006DB830[];
s32 func_001E9000(char *, char *);
void func_00370560(s32, void *);

static inline void Term(char *s) { s[*(s32 *)(s - 0xC)] = D_0072BFB4; }

/* Finds the document of a text with source 1. */
void func_001E49D8(TextLabel *self) {
    TextPanel *panel = self->panel;
    if (panel->style.source == 1) {
        TextPanel *names;
        Term(panel->key);
        char *key;
        names = self->panel;
        key = panel->key;
        Term(names->fileName);
        panel->document = func_001E9000(names->fileName, key);
        func_00370560(self->panel->document, D_006DB830);
    }
}
