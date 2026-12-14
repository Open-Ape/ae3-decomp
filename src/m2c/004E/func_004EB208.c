#include "common.h"

typedef struct {
    s32 a, b, c;
} Triple;

/* Copies [first, last) into raw storage at dst (placement copy: a null slot is skipped); returns the end of dst. */
Triple *func_004EB208(Triple *first, Triple *last, Triple *dst)
{
    for (; first != last; first++, dst++) {
        if (dst != 0) {
            s32 a = first->a;
            s32 b = first->b;
            s32 c = first->c;
            dst->a = a;
            dst->b = b;
            dst->c = c;
        }
    }
    return dst;
}

