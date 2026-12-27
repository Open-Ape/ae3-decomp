#include "common.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);

/* Always accepts a request to finish the turn action. */
s32 ShieldRobotTurn_tryComplete(void) {
    return 1;
}
