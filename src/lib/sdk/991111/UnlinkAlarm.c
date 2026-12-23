#include "common.h"

typedef struct Node {
    struct Node *next;
    struct Node *prev;
} Node;

extern Node *D_006A2E38;

Node *UnlinkAlarm(Node *n)
{
    Node *next;

    next = n->next;
    if (n->prev != 0) {
        n->prev->next = next;
    } else {
        D_006A2E38 = next;
    }
    if (next != 0) {
        next->prev = n->prev;
    }
    n->prev = 0;
    return next;
}
