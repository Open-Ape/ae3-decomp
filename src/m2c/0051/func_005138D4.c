#include "common.h"

typedef struct Node {
    struct Node *next;
    struct Node *prev;
} Node;

typedef struct List {
    Node *head;
} List;

extern s32 func_0044E47C(Node *n, s32 flag);
extern void func_00512258(Node *n, s32 flag);



void func_005138D4(List *l) {
    Node *n = l->head->next;
    while (n != l->head) {
        Node *cur = n;
        n = n->next;
        func_00512258(cur, 1);
    }
    {
        Node *h = l->head;
        h->next = h;
        h->prev = h;
    }
}
