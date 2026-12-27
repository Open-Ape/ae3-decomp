#include "common.h"
#include "m2c_macros.h"

M2C_UNK exdb_doNothingBeforeAccess();
extern s32 D_007406C8;

/* Returns how many rows the open exdb file has. */
s32 exdb_getRowCount(void) {
    exdb_doNothingBeforeAccess();
    return D_007406C8;
}
