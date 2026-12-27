#include "common.h"

s32 isdigit(s32);
s32 tolower(s32);

/* Inferred from the shift by four and the two ASCII offsets. */
s32 enemySystem_parseHexSuffix(const u8 *text) {
    u32 value = 0;
    u8 ch = *text;
    if (ch != 0) {
        const u8 *cursor = text;
        do {
            /* matching device: keep the shifted value in s1 and the folded character in s0. */
            register u32 shifted asm("s1") = value * 16;
            cursor++;
            register s32 lower asm("s0") = tolower((s8)ch);
            int digit = isdigit(lower);
            /* matching device: delay the addition until the digit test returns. */
            asm("" : "+r"(lower) : "r"(digit));
            /* matching device: t7 holds the sum and then the adjusted digit. */
            register u32 result asm("t7") = shifted + lower;
            shifted = result;
            result -= '0';
            if (!digit) {
                /* matching device: subtract the letter bias from the saved sum into t7. */
                asm("addiu %0,%1,-87" : "=r"(result) : "r"(shifted));
            }
            ch = *cursor;
            value = result;
        } while (ch != 0);
    }
    return (s32)value;
}
