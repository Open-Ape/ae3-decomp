#include "common.h"

/* Walks over the sound handles before their list is freed; there is nothing to destroy in them. */
void deque_destroyRange_SeHandle(s32 *arg0, s32 *arg1) {
    if (*arg0 != *arg1) {
        do {
            deque_incrementIterator_SeHandle(arg0);
        } while (*arg0 != *arg1);
    }
}
