#include "common.h"

/* Draws "count" indices from a shuffled pool and offers them to every node of the ring until none is left. */

struct IndexPool {
    s32 *items;
    s32 count;
    s32 remaining;
    inline IndexPool(s32 n) : items(0), count(n)
    {
        items = new s32[n];
        fill();
    }
    inline ~IndexPool() { delete[] items; }
    inline void fill()
    {
        for (s32 i = 0; i < count; i++)
            items[i] = i;
        remaining = count;
    }
};
struct IndexList {
    s32 *items;
    inline IndexList(s32 n) : items(new s32[n]) {}
    inline ~IndexList() { delete[] items; }
};
struct Node {
    u8 pad[0x44];
    Node *next;
    u8 pad48[0x98];
    s32 count;
};
struct NodeRing {
    Node *head;
    inline Node *after(Node *node)
    {
        if (!node)
            return head;
        return node->next != head ? node->next : 0;
    }
};
extern "C" {
extern NodeRing D_006B6530;
extern s32 D_006B6534;
s32 func_0018787C(IndexPool *);
s32 func_00607194(void *, s32 *, s32, s32);
void func_006045D8(Node *);

void func_00607034(void *self, s32 count)
{
    IndexPool pool(D_006B6534);
    IndexList list(count);
    for (s32 i = 0; i < count; i++)
        list.items[i] = func_0018787C(&pool);
    Node *node = 0;
    s32 index = 0;
    for (;;) {
        node = D_006B6530.after(node);
        if (!node || count <= 0)
            return;
        if (func_00607194(self, list.items, count, index++)) {
            func_006045D8(node);
            node->count++;
        }
    }
}
}
