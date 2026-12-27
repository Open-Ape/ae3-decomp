#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete(M2C_UNK *);

/* Frees the data block of the reader of trap_config.exdb; this copy is not used. */
void TrapConfig_destruct_base(M2C_UNK **arg0) {
    M2C_UNK *temp_t7;

    temp_t7 = *arg0;
    if (temp_t7 != NULL) {
        operator_delete(temp_t7);
    }
}
