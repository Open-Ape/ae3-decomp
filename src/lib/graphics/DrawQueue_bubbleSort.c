#include "common.h"

/* Cocktail (bidirectional bubble) sort of a linked list by its 32-bit key, through a table of (key, node) pairs
 * in the scratchpad at 0x70000000; mode 1 sorts ascending, mode 2 descending. Returns the new head. */

typedef struct Node {
    u32 key;
    struct Node *next;
} Node;

typedef struct Ent {
    u32 key;
    Node *node;
} Ent;

Node *DrawQueue_bubbleSort(Node *list, s32 mode)
{
    Ent *tbl;
    Ent *lo, *hi, *p1, *p2, *q, *last;
    Node *n0, *ret;
    Ent tmp;
    s32 n, i;

    if (list->next == 0)
        return list;

    tbl = (Ent *)0x70000000;
    n = 0;
    for (n0 = list; n0 != 0; n0 = n0->next) {
        ((volatile Ent *)tbl)[n].key = n0->key;
        ((volatile Ent *)tbl)[n].node = n0;
        n++;
    }
    lo = tbl;
    hi = &tbl[n - 1];

    switch (mode) {
    case 1:
        do {
            last = 0;
            for (p1 = lo; p1 < hi; p1++) {
                if (p1[0].key > p1[1].key) {
                    tmp = p1[0];
                    p1[0] = p1[1];
                    p1[1] = tmp;
                    last = p1;
                }
            }
            hi = last;
            if (last == 0)
                break;
            last = 0;
            for (p1 = hi; lo < p1; p1 = q) {
                q = p1 - 1;
                if (p1->key < q->key) {
                    tmp = *p1;
                    *p1 = *q;
                    *q = tmp;
                    last = p1;
                }
            }
            lo = last;
        } while (last != 0);
        break;
    case 2:
        do {
            last = 0;
            for (p2 = lo; p2 < hi; p2++) {
                if (p2[0].key < p2[1].key) {
                    tmp = p2[0];
                    p2[0] = p2[1];
                    p2[1] = tmp;
                    last = p2;
                }
            }
            hi = last;
            if (last == 0)
                break;
            last = 0;
            for (p2 = hi; lo < p2; p2 = q) {
                q = p2 - 1;
                if (p2->key > q->key) {
                    tmp = *p2;
                    *p2 = *q;
                    *q = tmp;
                    last = p2;
                }
            }
            lo = last;
        } while (last != 0);
        break;
    }

    ret = tbl[0].node;
    for (i = 0; i <= n - 2; i++)
        tbl[i].node->next = tbl[i + 1].node;
    i = n;
    tbl[i - 1].node->next = 0;
    return ret;
}
