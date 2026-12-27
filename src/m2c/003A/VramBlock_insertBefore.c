#include "common.h"
typedef struct Link { u32 next; u32 prev; } Link;
/* Puts a piece of video memory, which is not in this list yet, before another one in one of its four lists. */
void VramBlock_insertBefore(u32 node, s32 k, u32 at)
{
    Link *a = (Link *)((k << 3) + at);
    Link *n = (Link *)((k << 3) + node);
    u32 prev = a->prev;
    n->prev = prev;
    ((Link *)((k << 3) + prev))->next = node;
    a->prev = node;
    n->next = at;
}
