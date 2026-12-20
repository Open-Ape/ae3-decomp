#include "common.h"

/* Layout inferred from the item range and eight child pointers at 0x30. */
typedef struct Node {
    u8 pad0[0x20];
    void **begin, **end, **capacity;
    u8 branch;
    u8 pad2D[3];
    struct Node *child[8];
} Node;

void func_0027AA30(void *, void *, void *, u128);
s32 func_0027B8DC(Node *, u128);

void func_0027AD14(void *owner, Node *node, void *target, u128 value)
{
    /* matching device: preserve the point in s1 until the item walk ends. */
    register u128 point asm("s1") = value;

    int i = 0;
    if (node->end - node->begin > 0)
        goto items;

child:
    if (node->branch) {
        /* matching device: keep the search point in s2 across the child calls. */
        register u128 pos asm("s2") = point;
        int j;
        for (j = 7; j >= 0; j--) {
            Node **slot = (Node **)((u8 *)node + 0x30);
            if (*slot && func_0027B8DC(*slot, pos))
                func_0027AD14(owner, *slot, target, pos);
            node = (Node *)((u8 *)node + 4);
        }
    }
    return;

items:
    {
        void **start = node->begin;
        if (i >= node->end - start)
            goto child;
        func_0027AA30(owner, *(void **)((u8 *)start + (i++ << 2)), target, point);
        goto items;
    }
}
