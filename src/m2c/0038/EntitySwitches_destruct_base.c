#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete(M2C_UNK *);

/* Copy of the destructor for derived classes; frees the switches; nobody calls it. */
void EntitySwitches_destruct_base(M2C_UNK **arg0) {
    operator_delete(*arg0);
}
