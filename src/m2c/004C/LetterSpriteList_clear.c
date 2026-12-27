#include "common.h"

typedef struct ListNode {
    struct ListNode *next;
    struct ListNode *prev;
} ListNode;

typedef struct List {
    ListNode *node;
} List;

extern void free(void *);




/* Removes all letters from the list of one page of a font. */
void LetterSpriteList_clear(List *l) {
    ListNode *cur = l->node->next;
    while (cur != l->node) {
        ListNode *tmp = cur;
        cur = cur->next;
        free(tmp);
    }
    {
        ListNode *n = l->node;
        n->next = n;
        n->prev = n;
    }
}
