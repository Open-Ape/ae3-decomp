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
s32 IndexPool_take(IndexPool *);
s32 State_enemyspawn_isDrawn(void *, s32 *, s32, s32);
void State_enemyspawn_startSpawn(Node *);

/* Draws the given number of spawners by chance from all of the stage and lets each of them bring one enemy; called for
 * every round. */
void State_enemyspawn_startRandomSpawners(void *self, s32 count)
{
    IndexPool pool(D_006B6534);
    IndexList list(count);
    for (s32 i = 0; i < count; i++)
        list.items[i] = IndexPool_take(&pool);
    Node *node = 0;
    s32 index = 0;
    for (;;) {
        node = D_006B6530.after(node);
        if (!node || count <= 0)
            return;
        if (State_enemyspawn_isDrawn(self, list.items, count, index++)) {
            State_enemyspawn_startSpawn(node);
            node->count++;
        }
    }
}
}
