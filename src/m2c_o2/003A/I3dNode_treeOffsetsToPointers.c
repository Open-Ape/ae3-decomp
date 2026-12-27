#include "common.h"

/* The 16-byte stride and 24-bit count identify a table of child nodes. */
typedef struct Node {
    u32 data, info, children, link;
} Node;

s32 I3dNode_isValidType(s32);
extern void (*I3dNode_OffsetsToPointers[])(u32);

/* Turns the offsets in a record of a model file and in all records below it into addresses; returns 0, 3 or 4. */
s32 I3dNode_treeOffsetsToPointers(Node *n, u32 addr)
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
    if (!I3dNode_isValidType(type))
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
        I3dNode_OffsetsToPointers[type](data);
    }
    {
        u32 i;
        for (i = 0; i < count; i++) {
            s32 status = I3dNode_treeOffsetsToPointers(&((Node *)children)[i], base);
            if (status)
                return status;
        }
    }
    return 0;
}
