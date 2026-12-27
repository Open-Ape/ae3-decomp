#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete(M2C_UNK *);
extern M2C_UNK *D_006999F8;

/* Frees the frame counters of the player holding when a stage is left. */
void snapPlayer_deleteCounters(void) {
    operator_delete(D_006999F8);
    D_006999F8 = NULL;
}
