#include "common.h"

typedef struct Node { u8 pad[0x24]; struct Node *next; } Node;

void func_0023A628(void *self, Node *head, Node **first, Node **second)
{
    Node *p = head->next;
    Node *a, *b = 0;
    int even = 0;
    a = 0;
    while (p) {
        Node *next = p->next;
        if (even) {
            p->next = a;
            a = p;
        } else {
            p->next = b;
            b = p;
        }
        p = next;
        even ^= 1;
    }
    *first = a;
    *second = b;
    head->next = 0;
}
