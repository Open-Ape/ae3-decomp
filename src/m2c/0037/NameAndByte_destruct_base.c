#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete(M2C_UNK *);

/* Copy for derived classes: frees the one byte that belongs to the named object; nobody calls it. */
void NameAndByte_destruct_base(M2C_UNK **arg0) {
    operator_delete(*arg0);
}
