#include "common.h"
#include "m2c_macros.h"

M2C_UNK Octaword_fromText(M2C_UNK *, M2C_UNK *);
extern M2C_UNK D_006D5408;
extern M2C_UNK D_007351E0;

/* Makes the constant motion option of the file for enemies that rise out of the water and sink into it. */
void wat_initStatics(s32 arg0, s32 arg1) {
    if (((arg1 ^ 0xFFFF) | (arg0 ^ 1)) == 0) {
        Octaword_fromText(&D_007351E0, &D_006D5408);
    }
}
