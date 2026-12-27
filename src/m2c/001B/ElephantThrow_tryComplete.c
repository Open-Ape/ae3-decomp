#include "common.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);

/* Asks whether the throwing may end as done; always allowed, nothing is to be cleaned up. */
s32 ElephantThrow_tryComplete(void) {
    return 1;
}
