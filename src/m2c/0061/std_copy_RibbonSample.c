#include "common.h"

/* Copies a range of ribbon points forward and returns the end of the copy; used when the list of points is shortened. */
s128 *std_copy_RibbonSample(s128 *arg0, s128 *arg1, s128 *arg2) {
    s32 n;

    n = ((s32) arg1 - (s32) arg0) >> 5;
    while (n > 0) {
        n--;
        arg2[0] = arg0[0];
        arg2[1] = arg0[1];
        arg0 += 2;
        arg2 += 2;
    }
    return arg2;
}
