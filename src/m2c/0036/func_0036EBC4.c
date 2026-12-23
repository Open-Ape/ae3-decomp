#include "common.h"

typedef struct Node {
    struct Node *next;
    s32 pad;
    s32 size;
} Node;

extern Node *D_00744DB4;
s32 DIntr(void);
s32 EIntr(void);

s32 func_0036EBC4(void)
{
    s32 sum = 0;
    s32 r = DIntr();
    Node *head = D_00744DB4;
    Node *n;

    for (n = head->next; n != head; n = n->next)
        sum += n->size;
    if (r)
        EIntr();
    return sum << 7;
}
