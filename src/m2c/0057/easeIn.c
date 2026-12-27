#include "common.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);

/* Course of a movement that starts slowly and gets faster, for a part of the time from 0 to 1. */
f32 easeIn(f32 fparg0) {
    return fparg0 * fparg0;
}
