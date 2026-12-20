#include "common.h"

/* The count and child stride suggest the same node used by func_003A7BB8. */
typedef struct { u16 count, pad; u32 unknown, link; } Node;

/* matching device: -fno-schedule-insns keeps the link load before the second count test. */
void func_003A7C50(Node *p, u32 base)
{
    /* matching device: preserve the base and count in s4 and s1 across recursion. */
    register u32 origin asm("s4") = base;
    register u32 count asm("s1") = p->count;
    u32 link;
    if (count && !(count & 0x8000)) {
        /* matching device: preserve the loop's independent count test. */
        asm("" : "+r"(count) : "r"(p));
        link = p->link;
        /* matching device: initialize s2 in the count test delay slot. */
        register s32 i asm("s2") = 0;
        if (!count)
            goto adjust;
        Node *child = (Node *)link;
        do {
            func_003A7C50(child, origin);
            ++i;
            ++child;
        } while (i < (s32)count);
    }
    link = p->link;
adjust:
    if (link >= origin) {
        /* matching device: use a1 for the negative offset. */
        register u32 offset asm("a1") = -origin;
        if (link == (u32)-1)
            p->link = link = 0;
        if (link)
            p->link = link + offset;
        /* matching device: keep the original base live while applying the offset. */
        asm("" : : "r"(origin), "r"(offset));
    }
}
