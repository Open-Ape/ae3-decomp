#include "common.h"

s32 ipuQueue_isDone();
struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);

/* Tells how many of the given decoding jobs still run; the stream waits until the answer is 0. */
s32 ipicStream_countOpenJobs(s32 *arg0, s32 arg1) {
    s32 n = 0;
    s32 *p;
    s32 i;
    if (arg1 > 0) {
        p = arg0;
        i = arg1;
        do {
            i--;
            if (ipuQueue_isDone(*p) == 0) {
                n++;
            }
            p++;
        } while (i != 0);
    }
    return n;
}
