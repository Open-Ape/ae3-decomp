#include "common.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);

/* Returns 0 for every hit, so the process of the looking around of a monkey does not react to it. */
s32 monkey_LookAroundProcess_onHit(void) {
    return 0;
}
