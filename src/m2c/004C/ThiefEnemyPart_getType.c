#include "common.h"
#include "m2c_macros.h"

M2C_UNK Octaword_fromText(M2C_UNK *, M2C_UNK *);
extern M2C_UNK D_006D1BF8;
extern s8 D_0072D150;
extern M2C_UNK D_00771EB0;

/* Returns the cached zak_dro type identifier, creating it on the first request. */
M2C_UNK *ThiefEnemyPart_getType(void) {
    if (D_0072D150 == 0) {
        Octaword_fromText(&D_00771EB0, &D_006D1BF8);
        D_0072D150 = 1;
    }
    return &D_00771EB0;
}
