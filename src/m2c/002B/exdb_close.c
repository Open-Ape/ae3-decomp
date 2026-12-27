#include "common.h"
#include "m2c_macros.h"

M2C_UNK ExdbReader_clear(s32 *);
M2C_UNK exdb_doNothingBeforeAccess();
extern s32 D_007406A8;

/* Ends the work with the open exdb file; called when all of its rows have been converted. */
void exdb_close(void) {
    exdb_doNothingBeforeAccess();
    D_007406A8 = 0;
    ExdbReader_clear(&D_007406A8);
}
