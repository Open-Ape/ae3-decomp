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

/* The handler behind the given one, the first one for 0, and 0 behind the last one. */
extern "C" Node *DemoChunkHandlerRing_next(List *list, Node *node) {
    return advance(list, node);
}

/* The stream behind the given one, the first one for 0, and 0 behind the last one. */
extern "C" Node *DemoStreamRing_next(List *list, Node *node) {
    return advance(list, node);
}

/* The stream behind the given one, the first one for 0, and 0 behind the last one. */
extern "C" Node *IpicStreamRing_next(List *list, Node *node) {
    return advance(list, node);
}
