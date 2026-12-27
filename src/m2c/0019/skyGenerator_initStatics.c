#include "common.h"
#include "m2c_macros.h"

M2C_UNK Octaword_fromText(s128 *, M2C_UNK *);
extern M2C_UNK D_006D2398;
extern s128 D_00733060;

/* Builds the shared fx_zak_PlnKill1_m effect name during static initialization. */
void skyGenerator_initStatics(s32 arg0, s32 arg1) {
    if (((arg1 ^ 0xFFFF) | (arg0 ^ 1)) == 0) {
        Octaword_fromText(&D_00733060, &D_006D2398);
    }
}
