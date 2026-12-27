#include "common.h"
#include "m2c_macros.h"

M2C_UNK *operator_new(M2C_UNK);
extern M2C_UNK *D_00699A00;

/* Makes the only reader of trap_config.exdb; called when the object that holds the common parts of the traps is made. */
void trapConfig_create(void) {
    M2C_UNK *temp_v0;

    temp_v0 = operator_new(4);
    TrapConfig_construct(temp_v0);
    D_00699A00 = temp_v0;
}
