#include "common.h"

/* The count, link and recursive stride suggest a 12-byte node. */
typedef struct { u16 count; u16 pad; u32 unknown; u32 link; } Node;

void func_003A7BB8(Node *p, u32 base)
{
    u32 link = p->link;
    u32 count = p->count;
    if (link < base) {
        if (link == (u32)-1) {
            p->link = 0;
            link = 0;
        }
        if (link)
            p->link = link + base;
    }
    if (count && !(count & 0x8000)) {
        /* matching device: keep the second count test and load the child link in its delay slot. */
        asm("" : "+r"(count) : "r"(p));
        p = (Node *)p->link;
        if (!count)
            return;
        /* matching device: bind the relocation base before the child loop. */
        register u32 origin asm("s2") = base;
        Node *entry = p;
        s32 left = count;

        do {
            func_003A7BB8(entry, origin);
            --left;
            ++entry;
        } while (left);
    }
}
