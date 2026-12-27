#include "common.h"

typedef s32 (*PackFn)(s32 a, s32 b, s32 c, s32 d);
extern PackFn DrawQueue_SortFunctions[];

typedef struct Sub {
    s32 x0;
    s32 x4;
} Sub;

typedef struct Node {
    s32 x0;
    s32 x4;
    u8 pad8[4];
    Sub *xC;
    u8 pad10[4];
    s32 x14;
    s32 x18;
    s32 x1C;
    u8 pad20[4];
    s32 x24;
} Node;

s32 DrawQueue_sort(Node *node)
{
    if (node->x24 != 0) {
        node->xC->x4 = 0;
        node->x4 = DrawQueue_SortFunctions[node->x14](node->x4, node->x18, node->x1C, node->x24);
    }
    return 0;
}
