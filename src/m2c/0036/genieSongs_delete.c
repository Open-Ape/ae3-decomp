#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete(M2C_UNK **);
extern M2C_UNK **D_006981AC;

/* Frees the list of the songs for the genie's dance when the sound system ends. */
void genieSongs_delete(void) {
    operator_delete(D_006981AC);
    D_006981AC = NULL;
}
