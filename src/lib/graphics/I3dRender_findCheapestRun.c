#include "common.h"

typedef struct Node {
    struct Node *next;
    struct Node *prev;
    u8 pad8[0x18];
    u32 flags;
    u8 pad24[0x8];
    s32 size;
} Node;

void I3dRender_findCheapestRun(u8 *obj, Node *start, s32 limit, Node **outA, Node **outB)
{
    Node *cur;
    s32 best;
    s32 cost;
    s32 total;

    *outA = 0;
    *outB = 0;
    while (start->next != ((Node *)(obj + 0x6868)) && (start->next->flags & 0x1000)) {
        start = start->next;
    }
    cur = start;
    best = 0x7FFFFFFF;
    cost = 0;
    total = 0;
    while (start != ((Node *)(obj + 0x6868)) && (start->flags & 0x1000)) {
        while (cur != ((Node *)(obj + 0x6868)) && (cur->flags & 0x1000) && total < limit) {
            total += cur->size;
            if (cur->flags & 0x10) {
                cost += cur->size;
            }
            cur = cur->prev;
        }
        if (total < limit) {
            return;
        }
        if (cost < best) {
            *outA = start;
            best = cost;
            *outB = cur;
        }
        total -= start->size;
        if (((volatile Node *)start)->flags & 0x10) {
            cost -= start->size;
        }
        start = start->prev;
    }
}
