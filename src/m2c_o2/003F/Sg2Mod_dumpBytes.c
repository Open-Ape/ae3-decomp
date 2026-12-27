#include "common.h"

int printf(const char *, ...);
int putchar(int);
extern const char D_0072C488[];

/* Prints bytes to the debug output, 16 per line; nothing in the game calls it. */
void Sg2Mod_dumpBytes(const u8 *data, s32 count)
{
    s32 i;
    for (i = 0; i < count; i++) {
        printf(D_0072C488, *(data + i));
        if ((i & 15) == 15)
            putchar(10);
    }
}
