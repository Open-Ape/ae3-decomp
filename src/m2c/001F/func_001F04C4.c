#include "text_command.h"

void func_001E1F5C(void *, s32);
char *func_001E1FE4(s32, const char *);
void memcpy(void *, const void *, u32);
extern const char D_006DC4A0[];

/* Gives a command a copy of its letters. */
void func_001F04C4(TextCommand *self, const char *letters, u32 length) {
    char *copy;
    s32 size = length + 8;

    if (letters == NULL) {
        self->letters = NULL;
        return;
    }
    copy = func_001E1FE4(size, D_006DC4A0);
    self->letters = copy;
    func_001E1F5C(copy, size);
    memcpy(self->letters, letters, length);
}
