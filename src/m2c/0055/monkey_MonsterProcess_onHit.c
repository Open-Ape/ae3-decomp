#include "common.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);

/* Returns 0 for every hit, so the process of the giant monkey does not react to it. */
s32 monkey_MonsterProcess_onHit(void) {
    return 0;
}
