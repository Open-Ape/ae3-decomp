#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
M2C_UNK ExdbReader_construct(M2C_UNK *);
M2C_UNK ExdbReader_destruct(M2C_UNK *);
extern M2C_UNK D_007406A8;

/* Makes or frees the only reader for exdb files, at the start and the end of the program. */
void tableBase_initStatics(s32 arg0, s32 arg1) {
    s32 temp_s0;

    temp_s0 = arg1 ^ 0xFFFF;
    if ((temp_s0 | (arg0 ^ 1)) == 0) {
        ExdbReader_construct(&D_007406A8);
    }
    if ((temp_s0 | arg0) == 0) {
        ExdbReader_destruct(&D_007406A8);
    }
}
