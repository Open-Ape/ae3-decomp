#include "common.h"

void kputchar(s32 c);

/* putchar-style wrapper: a newline is sent as CR LF. */
void serialPutchar(s32 c)
{
    if (c == '\n') {
        kputchar('\r');
        kputchar('\n');
        return;
    }
    kputchar(c);
}
