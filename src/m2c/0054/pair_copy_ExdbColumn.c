#include "common.h"
#include "m2c_macros.h"

M2C_UNK string_constructCopy();

/* Copies one entry, a name with its pointer, into a new node; for the map from column name to column record in the
 * reader for exdb files. */
void pair_copy_ExdbColumn(void *arg0, void *arg1) {
    string_constructCopy(arg0, arg1);
    M2C_FIELD(arg0, s32 *, 4) = (s32) M2C_FIELD(arg1, s32 *, 4);
}
