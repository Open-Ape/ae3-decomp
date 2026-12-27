#include "common.h"

/* Exchanges two pointers; used when two lists of points swap their contents while a triangle is clipped. */
void swap_VectorPointer(s32 *arg0, s32 *arg1) {
    s32 temp_t6;

    temp_t6 = *arg0;
    *arg0 = *arg1;
    *arg1 = temp_t6;
}
