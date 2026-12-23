#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityTable_clearRunsAlways(void *);
extern void *D_00647A5C;

void entities_clearRunsAlways(void) {
    EntityTable_clearRunsAlways(D_00647A5C);
}
