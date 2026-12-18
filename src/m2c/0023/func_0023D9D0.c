#include "common.h"

s32 isdigit(s32);

f32 func_0023D9D0(s8 **input)
{
    f32 result;
    f32 divisor;
    f32 value;
    f32 sign;
    s32 started;
    /* matching device: keep the old cursor in t5 during the sign test. */
    register s8 *cursor asm("t5");
    s8 *next;
    s8 lookahead;
    s8 c;

    value = 0.0f;
    divisor = 0.0f;
    started = 0;
    sign = 1.0f;
scan:
    if ((isdigit(**input) == 0) && (lookahead = **input, (lookahead != '.'))
        && (lookahead != '+') && (lookahead != '-')) {
        if (divisor != 0.0f) {
            value /= divisor;
        }
        result = sign * value;
    } else {
        cursor = *input;
        c = *cursor;
        if ((c == '+') || (c == '-')) {
            result = 0.0f;
            if (started == 0) {
                if (c == '-') {
                    sign = -1.0f;
                }
                next = cursor + 1;
                started = 1;
                goto advance;
            }
        } else {
            started = 1;
            if (c == '.') {
                result = 0.0f;
                if (divisor == 0.0f) {
                    divisor = 1.0f;
                    goto nextDigit;
                }
            } else {
                divisor *= 10.0f;
                value = (value * 10.0f) + (f32) (c - '0');
nextDigit:
                next = cursor + 1;
advance:
                /* matching device: keep the old and advanced cursors distinct. */
                asm("" : "+r"(next) : "r"(cursor));
                *input = next;
                goto scan;
            }
        }
    }
    return result;
}
