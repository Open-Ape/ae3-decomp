#include "common.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);

/* Tells the ring where a stream keeps the pointers to its neighbours. */
s32 DemoStreamRing_getLink(s32 arg0, s32 arg1) {
    return arg1;
}
