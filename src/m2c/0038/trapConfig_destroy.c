#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete(M2C_UNK *);
extern M2C_UNK *D_00699A00;

/* Takes the only reader of trap_config.exdb down together with the common parts of the traps. */
void trapConfig_destroy(void) {
    M2C_UNK *temp_s0;

    temp_s0 = D_00699A00;
    if (temp_s0 != NULL) {
        TrapConfig_destruct(temp_s0);
        operator_delete(temp_s0);
    }
    D_00699A00 = NULL;
}
