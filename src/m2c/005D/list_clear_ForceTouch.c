#include "common.h"

typedef struct ListNode {
    struct ListNode *next;
    struct ListNode *prev;
} ListNode;

typedef struct List {
    ListNode *node;
} List;

extern void free(void *);




/* Empties the list of segments that the player touches; called at the start of each frame and when the object is
 * removed. */
void list_clear_ForceTouch(List *l) {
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
