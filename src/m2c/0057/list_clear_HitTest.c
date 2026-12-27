#include "common.h"

typedef struct Node {
    struct Node *next;
    struct Node *prev;
} Node;

typedef struct List {
    Node *head;
} List;

extern s32 boss_AttachmentList_freeNode(Node *n, s32 flag);
extern s32 list_freeNode_HitTest(Node *n, s32 flag);



/* Empties the list without freeing the attacks that it points to. */
void list_clear_HitTest(List *l) {
    Node *n = l->head->next;
    while (n != l->head) {
        Node *cur = n;
        n = n->next;
        list_freeNode_HitTest(cur, 1);
    }
    {
        Node *h = l->head;
        h->next = h;
        h->prev = h;
    }
}
