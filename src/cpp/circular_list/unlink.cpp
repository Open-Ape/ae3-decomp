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

/* Takes a handler out of the ring of all handlers. */
extern "C" void DemoChunkHandlerRing_remove(List *list, Node *node) {
    unlinkNode(list, node);
}

/* Takes a stream out of the ring of all demo streams. */
extern "C" void DemoStreamRing_remove(List *list, Node *node) {
    unlinkNode(list, node);
}

/* Takes a stream out of the ring of all picture streams. */
extern "C" void IpicStreamRing_remove(List *list, Node *node) {
    unlinkNode(list, node);
}
