#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete(M2C_UNK **);

/* Frees the record with address and size of one raw table file; called for each entry of the list after all tables
 * have been read. */
void ExdbFileDestroyer_visit(s32 arg0, s32 arg1, M2C_UNK **arg2) {
    operator_delete(arg2);
}
