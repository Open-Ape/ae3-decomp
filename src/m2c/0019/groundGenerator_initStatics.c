#include "common.h"
#include "m2c_macros.h"

M2C_UNK Octaword_fromText(M2C_UNK *, M2C_UNK *);
extern M2C_UNK D_006D1E20;
extern M2C_UNK D_00732F80;

/* Builds the shared fx_zak_ComKill2_m effect name during static initialization. */
void groundGenerator_initStatics(s32 arg0, s32 arg1) {
    if (((arg1 ^ 0xFFFF) | (arg0 ^ 1)) == 0) {
        Octaword_fromText(&D_00732F80, &D_006D1E20);
    }
}
