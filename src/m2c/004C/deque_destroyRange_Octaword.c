#include "common.h"

s32 *deque_incrementIterator_Octaword(s32 *arg0);

/* Walks over the names of a deque that is being destroyed; the names themselves need no cleaning up. */
void deque_destroyRange_Octaword(s32 *arg0, s32 *arg1) {
    if (*arg0 != *arg1) {
        do {
            deque_incrementIterator_Octaword(arg0);
        } while (*arg0 != *arg1);
    }
}
