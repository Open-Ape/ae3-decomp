#include "common.h"
#include "m2c_macros.h"

M2C_UNK Octaword_fromText(M2C_UNK *, M2C_UNK *);
extern M2C_UNK D_006D14A8;
extern s8 D_0072CE40;
extern M2C_UNK D_00771E50;

/* Returns the cached zak_btk_nrm type name, creating it on the first request. */
M2C_UNK *ButankoEnemyPart_getType(void) {
    if (D_0072CE40 == 0) {
        Octaword_fromText(&D_00771E50, &D_006D14A8);
        D_0072CE40 = 1;
    }
    return &D_00771E50;
}
