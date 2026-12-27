#include "common.h"

extern s32 string_constructCopy(void *a0, void *a1);

/* Returns the word that streams write and read for a false value. */
void *std_numpunct_char_do_falsename(void *a0, u8 *a1) {
    string_constructCopy(a0, a1 + 0x14);
    return a0;
}
