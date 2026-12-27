#include "common.h"
#include "m2c_macros.h"

M2C_UNK Octaword_fromText(M2C_UNK *, M2C_UNK *);
extern M2C_UNK D_006D6308;
extern s8 D_0072D348;
extern M2C_UNK D_00771FD0;

/* Gives the type name of this enemy, zak_zou_nrm; the name is made at the first call. */
M2C_UNK *ElephantEnemyPart_getType(void) {
    if (D_0072D348 == 0) {
        Octaword_fromText(&D_00771FD0, &D_006D6308);
        D_0072D348 = 1;
    }
    return &D_00771FD0;
}
