#include "common.h"

/* The 16-byte stride and 24-bit count identify a table of child nodes. */
typedef struct Node {
    u32 data, info, children, link;
} Node;

s32 func_003A8408(s32);
extern void (*D_0069A310[])(u32);

s32 func_003A85E0(Node *n, u32 addr)
{
    u32 base = addr;
    /* matching device: the sign test is a compare with a variable that is zero (slti); a literal 0 becomes a
       shift by 31. */
    s32 zero = 0;
    u32 info = n->info;
    u32 children = n->children;
    u32 data = n->data;
    u32 link = n->link;
    u32 type = (info >> 24) & 0x7F;
    s32 skip = (s32)info < zero;
    u32 count = (info << 8) >> 8;
    if (!func_003A8408(type))
        return 4;
    /* Each test and its add share a source line: split over two lines, type and base trade registers. */
    if (data) data += base;
    if (children) children += base;
    if (link) link += base;
    n->data = data;
    n->children = children;
    n->link = link;
    if (data && !skip) {
        if (type >= 90)
            return 3;
        D_0069A310[type](data);
    }
    {
        u32 i;
        for (i = 0; i < count; i++) {
            s32 status = func_003A85E0(&((Node *)children)[i], base);
            if (status)
                return status;
        }
    }
    return 0;
}
