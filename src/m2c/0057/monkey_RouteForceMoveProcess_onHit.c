#include "common.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);

/* Answer to a hit during the route action !force_move: it has no effect and costs the monkey no stamina. */
s32 monkey_RouteForceMoveProcess_onHit(void) {
    return 3;
}
