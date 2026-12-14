#include "common.h"

void *memcpy(void *, const void *, u32);

typedef struct {
    s32 f0, f4;
    char text[0x400];
    u32 length;
} TextBuffer;

/* Appends n bytes to the buffer when they fit, keeping it zero-terminated. */
void func_0049AE58(TextBuffer *self, const void *src, u32 n)
{
    if (self->length + n < 0x3FF) {
        memcpy(self->text + self->length, src, n);
        {
            u32 length = self->length + n;
            self->length = length;
            self->text[length] = 0;

        }
    }
}
