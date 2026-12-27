#include "common.h"

/* The link at +0 leads back to the sentinel. The object at +8 supplies the predicate. */
typedef struct Item Item;
typedef struct Node Node;
struct Item {
    s32 (**table)(Item *);
};
struct Node {
    Node *next;
    Node *prev;
    Item *item;
};

/* First request in the list that says it is active, or 0; the order is by priority. */
Item *CameraRequestList_findActive(Node **list)
{
    Item *result = NULL;
    Node *head = *list;
    Node *node = head->next;
    u32 different = (u32)node ^ (u32)head;

    if (different) {
        /* matching device: keep the second empty-list check and its stack store. */
        asm volatile("" : : "r"(different));
        Node *cursor = node;
        if (different) {
            for (;;) {
                Item *item = node->item;
                if (!(item->table[0](item) & 0xFF)) {
                    /* matching device: reload the cursor independently on the loop path. */
                    asm volatile("" : "+m"(cursor));
                    Node *current = cursor;
                    /* matching device: keep the reloaded sentinel in t7 as the link advances. */
                    register Node *sentinel asm("t7") = *list;
                    node = current->next;
                    cursor = node;
                    if (node != sentinel)
                        continue;
                    /* matching device: clear the result after the branch delay slot. */
                    asm volatile("");
                    result = NULL;
                } else {
                    result = cursor->item;
                }
                break;
            }
        }
    }
    return result;
}
