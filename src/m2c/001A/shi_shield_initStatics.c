#include "common.h"
#include "m2c_macros.h"

M2C_UNK Octaword_fromText(M2C_UNK *, M2C_UNK *);
extern M2C_UNK D_006D3970;
extern M2C_UNK D_006D3980;
extern M2C_UNK D_007340B0;
extern M2C_UNK D_007340D0;

/* Initializes the shield center marker and break effect names during static initialization. */
void shi_shield_initStatics(s32 arg0, s32 arg1) {
    if (((arg1 ^ 0xFFFF) | (arg0 ^ 1)) == 0) {
        Octaword_fromText(&D_007340B0, &D_006D3970);
        Octaword_fromText(&D_007340D0, &D_006D3980);
    }
}
