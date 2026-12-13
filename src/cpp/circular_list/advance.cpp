#include "circular_list.h"

namespace CircularList {
static inline __attribute__((always_inline)) Node *advance(List *list, Node *node) {
    if (!node)
        return list->head;
    Node *next = list->link(node)->next;
    return next == list->head ? 0 : next;
}
}

using namespace CircularList;

extern "C" Node *func_004A916C(List *list, Node *node) {
    return advance(list, node);
}

extern "C" Node *func_00508684(List *list, Node *node) {
    return advance(list, node);
}

extern "C" Node *func_005086D4(List *list, Node *node) {
    return advance(list, node);
}

extern "C" Node *func_00519620(List *list, Node *node) {
    return advance(list, node);
}

extern "C" Node *func_0057F1E4(List *list, Node *node) {
    return advance(list, node);
}
