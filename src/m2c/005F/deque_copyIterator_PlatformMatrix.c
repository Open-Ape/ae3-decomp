#include "common.h"

/* Copies a place in the list of last matrices of a platform. */
void deque_copyIterator_PlatformMatrix(s32 *arg0, s32 *arg1) {
    s32 a = arg1[0];
    s32 b = arg1[1];
    s32 c = arg1[2];
    s32 d = arg1[3];
    arg0[0] = a;
    arg0[1] = b;
    arg0[2] = c;
    arg0[3] = d;
}
