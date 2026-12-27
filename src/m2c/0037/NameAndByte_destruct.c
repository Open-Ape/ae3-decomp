#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete(M2C_UNK *);

/* Frees the one byte that belongs to the named object; nobody calls it. */
void NameAndByte_destruct(M2C_UNK **arg0) {
    operator_delete(*arg0);
}
