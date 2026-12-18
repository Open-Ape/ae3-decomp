#include "common.h"
#include "m2c_macros.h"

/* The initializer stores text at 0, a token at 0x100 and two counters at 0x140. */
s8 *func_00385790(s8 *text)
{
    s8 *result = NULL;

    if (M2C_FIELD(text, s32 *, 0x144) < M2C_FIELD(text, s32 *, 0x140)) {
        s8 *out = text + 0x100;
        s32 index;
        s8 next;

        do {
            index = M2C_FIELD(text, s32 *, 0x144);
            /* matching device: keep the input byte in t6 through the cursor update. */
            register u8 value asm("t6") = *(u8 *)(text + index);
            index++;
            M2C_FIELD(text, s32 *, 0x144) = index;
            *out = value;
            /* matching device: tie the base of the next load to the output byte. */
            __asm__("" : "+r"(text) : "m"(*out));
            next = text[index];
            out++;
        } while (next != '%' && next);

        s32 end = index + 1;
        /* matching device: order the terminator between the increment and cursor store. */
        __asm__("sb $0,%0" : "=m"(*out) : "r"(end));
        M2C_FIELD(text, s32 *, 0x144) = end;
        /* matching device: keep the null result live through the last store. */
        __asm__ volatile("" : : "r"(result));
        result = text + 0x100;
    }
    return result;
}
