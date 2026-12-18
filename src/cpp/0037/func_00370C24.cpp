#include "common.h"

static inline bool isSpace(int c)
{
    bool result = false;
    if (c == ' ' || c == '\t' || c == '\n')
        result = true;
    return result;
}

static inline bool isSeparator(int c)
{
    /* matching device: mask the last whitespace test from t3 into t7. */
    register bool space asm("t3") = isSpace(c);
    register s32 test asm("t7") = (u8)space;
    return test;
}

extern "C" s32 func_00370C24(const char *p)
{
    while (isSpace(*p))
        ++p;

    /* matching device: reload the character after skipping leading whitespace. */
    asm volatile("" ::: "memory");
    s32 count = 0;
    if (*p) {
        /* matching device: keep the original byte in t5 and its signed value in t4. */
        register int byte asm("t5");
        register s8 ch asm("t4");
        do {
            /* The input format requires a delimiter after each word. */
            while (!isSpace(*p))
                ++p;
            ++count;
            while ((byte = *(const u8 *)p, ch = (s8)byte, isSeparator(ch))) {
                if (ch == '\n')
                    return count;
                ++p;
            }
        } while (byte);
    }
    return count;
}
