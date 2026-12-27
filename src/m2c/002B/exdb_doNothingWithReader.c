#include "common.h"
#include "m2c_macros.h"

M2C_UNK ExdbReader_doNothing(s32 *);
extern s32 D_007406A8;

/* Has no effect and is never called; probably once printed the open exdb file for debugging. */
void exdb_doNothingWithReader(void) {
    ExdbReader_doNothing(&D_007406A8);
}
