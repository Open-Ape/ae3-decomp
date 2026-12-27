#include "common.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);

/* Answer to a hit during the route action !wait_trigger: it has no effect and costs the monkey no stamina. */
s32 monkey_RouteWaitTriggerProcess_onHit(void) {
    return 3;
}
