/*
 * Measures how much of the stack has been used (see the header).
 */
#include "game/system/stack_check.h"

typedef int Words __attribute__((mode(V4SI)));
typedef short Halves __attribute__((mode(V8HI)));

extern "C" {

extern u8 D_1FA0000[];              /* not data: the address where the stack begins, set by the linker */
extern u8 D_60000[];                /* not data: the size of the stack */
extern const Words stackCheck_pattern; /* the text "sTaCkChEcKmAgIc" with its 0 */

void stackCheck_fill()
{
    s128 pattern = (s128)stackCheck_pattern;
    s128 *p = (s128 *)D_1FA0000;
    s32 count = (s32)D_60000;
    count /= 16;
    for (s32 i = 0; i < count; i++)
        *p++ = pattern;
}

void stackCheck_getStack(u8 **start, u8 **size)
{
    if (start)
        *start = D_1FA0000;
    if (size)
        *size = D_60000;
}

/* 0 if all four words are equal. */
static inline s64 differs(Words a, Words b)
{
    Halves equal = __builtin_mips5900_ppach((Halves)(s128)0, (Halves)__builtin_mips5900_pceqw(a, b));
    s64 result;
    /* The lower 64 bits, inverted. */
    asm("nor %0,$0,%1" : "=r"(result) : "r"(equal));
    return result;
}

s32 stackCheck_getUsedBytes()
{
    Words pattern = stackCheck_pattern;
    Words *p = (Words *)D_1FA0000;
    s32 size = (s32)D_60000;
    for (s32 i = 0; i < size; i += 64) {
        if (differs(*p, pattern))
            return size - i;
        p = (Words *)((u8 *)p + 64);
    }
    return 0;
}

s32 stackCheck_isOverrun()
{
    return differs(*(Words *)D_1FA0000, stackCheck_pattern) != 0;
}

}
