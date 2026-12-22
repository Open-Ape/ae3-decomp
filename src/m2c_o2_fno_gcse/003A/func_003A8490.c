#include "common.h"

/* The 16-byte stride and 24-bit count identify a table of child nodes. */
typedef struct Node {
    u32 data, info, children, link;
} Node;

s32 func_003A8408(s32);
extern void (*D_0069A1A8[])(u32);

/* Turns the addresses of a node tree back into offsets from the base; the reverse of func_003A85E0. */
s32 func_003A8490(Node *n, u32 addr)
{
    u32 base = addr;
    /* matching device: the sign test is a compare with a variable that is zero (slti). */
    s32 zero = 0;
    u32 info = n->info;
    u32 children = n->children;
    u32 data = n->data;
    u32 link = n->link;
    u32 type = (info >> 24) & 0x7F;
    s32 skip = (s32)info < zero;
    u32 count = (info << 8) >> 8;
    u32 oldData, oldChildren, oldLink;
    s32 known = func_003A8408(type);
    oldData = data;
    oldChildren = children;
    oldLink = link;
    if (!known)
        return 4;
    if (data && !skip) {
        if (type >= 90)
            return 3;
        D_0069A1A8[type](data);
    }
    {
        u32 i;
        for (i = 0; i < count; i++) {
            s32 status = func_003A8490(&((Node *)oldChildren)[i], base);
            if (status)
                return status;
        }
    }
    /* matching device: ties the header fields together so that the three stores stay in order. */
    asm("" : "=m"(n->info) : "m"(n->children));
    if (oldData) data = oldData - base;
    if (oldChildren) children = oldChildren - base;
    if (oldLink) link = oldLink - base;
    n->link = link;
    n->data = data;
    n->children = children;
    return 0;
}
