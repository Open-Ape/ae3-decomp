#include "common.h"
#include "m2c_macros.h"

M2C_UNK Octaword_fromText(M2C_UNK *, M2C_UNK *);
extern s8 D_0072D190;
extern M2C_UNK D_00771FF0;

/* Gives the name of the place to which the enemy belongs; empty for the elephant. */
M2C_UNK *ElephantEnemyPart_getPlace(void) {
    if (D_0072D190 == 0) {
        Octaword_fromText(&D_00771FF0, NULL);
        D_0072D190 = 1;
    }
    return &D_00771FF0;
}
