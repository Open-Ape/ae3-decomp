#include "circular_list.h"

namespace CircularList {
static inline __attribute__((always_inline)) void unlinkNode(List *list, Node *node) {
    Link *item = list->link(node);
    if (item->previous && item->next) {
        if (item->previous == node) {
            list->head = 0;
        } else {
            Link *before = list->link(item->previous);
            Link *after = list->link(item->next);
            if (list->head == node)
                list->head = item->next;
            before->next = item->next;
            after->previous = item->previous;
        }
        item->previous = 0;
        item->next = 0;
    }
}
}

using namespace CircularList;

extern "C" void func_004A91C4(List *list, Node *node) {
    unlinkNode(list, node);
}

extern "C" void func_00508448(List *list, Node *node) {
    unlinkNode(list, node);
}

extern "C" void func_005085C8(List *list, Node *node) {
    unlinkNode(list, node);
}

extern "C" void func_00519564(List *list, Node *node) {
    unlinkNode(list, node);
}

extern "C" void func_00519734(List *list, Node *node) {
    unlinkNode(list, node);
}

extern "C" void func_0057F128(List *list, Node *node) {
    unlinkNode(list, node);
}
