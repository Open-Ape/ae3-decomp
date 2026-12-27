#include "common.h"

typedef struct Node Node;
typedef struct Link {
    Node *next;
    Node *prev;
} Link;
struct Node {
    Link link[4];
};

/* Takes a piece of video memory out of one of its four lists and links it with itself. */
void VramBlock_unlink(Node *n, s32 i) {
    Node *next = n->link[i].next;
    next->link[i].prev = n->link[i].prev;
    n->link[i].prev->link[i].next = next;
    n->link[i].prev = n;
    n->link[i].next = n;
}
