#include "common.h"
typedef struct Node Node;
Node *DrawQueue_bubbleSort(s32 a, s32 b, s32 c);
Node *DrawQueue_radixSort(s32 a, s32 b, s32 c);
Node *DrawQueue_sortByKey(s32 a, s32 b, s32 c, u32 d)
{
    Node *list;
    if (d < 0x20) {
        list = DrawQueue_bubbleSort(a, b, c);
    } else {
        list = DrawQueue_radixSort(a, b, c);
    }
    return list;
}
