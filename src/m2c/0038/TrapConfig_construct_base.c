#include "common.h"
#include "m2c_macros.h"

M2C_UNK *operator_new(M2C_UNK);

/* Makes the reader of trap_config.exdb with a data block of one byte that nobody uses; this copy is not used. */
void TrapConfig_construct_base(M2C_UNK **arg0) {
    *arg0 = operator_new(1);
}
