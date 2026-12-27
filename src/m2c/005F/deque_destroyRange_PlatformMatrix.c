#include "common.h"

s32 *deque_incrementIterator_PlatformMatrix(s32 *arg0);

/* Walks over all last matrices of a platform before they are freed; matrices need no destructor. */
void deque_destroyRange_PlatformMatrix(s32 *arg0, s32 *arg1) {
    if (*arg0 != *arg1) {
        do {
            deque_incrementIterator_PlatformMatrix(arg0);
        } while (*arg0 != *arg1);
    }
}
