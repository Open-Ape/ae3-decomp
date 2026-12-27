#include "common.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);

/* Returns zero without any extra work for the sky generator's idle state. */
s32 SkyGenerator_updateIdle(void) {
    return 0;
}
