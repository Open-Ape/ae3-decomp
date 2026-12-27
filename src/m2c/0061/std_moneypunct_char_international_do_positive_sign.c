#include "common.h"

extern s32 string_constructCopy(void *a0, void *a1);

/* Returns the sign text for positive amounts in the international currency format. */
void *std_moneypunct_char_international_do_positive_sign(void *a0, u8 *a1) {
    string_constructCopy(a0, a1 + 0x14);
    return a0;
}
