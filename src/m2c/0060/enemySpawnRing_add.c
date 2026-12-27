#include "common.h"

typedef struct Node {
    u8 pad[0x40];
    struct Node *prev;
    struct Node *next;
} Node;

/* Inserts node before the head of a circular list (it becomes the last element). */
void enemySpawnRing_add(void *unused, Node *node, Node **head)
{
    Node *h = *head;
    if (h == 0) {
        node->next = node;
        node->prev = node;
        *head = node;
    } else {
        Node *last = h->prev;
        node->prev = last;
        node->next = *head;
        h->prev = node;
        last->next = node;
    }
}
