#include "common.h"

extern s32 string_constructCopy(void *a0, void *a1);

/* Returns the sizes of the digit groups in the local currency format. */
void *std_moneypunct_char_local_do_grouping(void *a0, u8 *a1) {
    string_constructCopy(a0, a1 + 0xC);
    return a0;
}
