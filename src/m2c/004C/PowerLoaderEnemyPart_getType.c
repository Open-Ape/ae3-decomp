#include "common.h"
#include "m2c_macros.h"

M2C_UNK Octaword_fromText(M2C_UNK *, M2C_UNK *);
extern M2C_UNK D_006D31B0;
extern s8 D_0072D1A8;
extern M2C_UNK D_00771F10;

/* Returns the cached enemy type zak_pow_nrm, constructing it on the first request. */
M2C_UNK *PowerLoaderEnemyPart_getType(void) {
    if (D_0072D1A8 == 0) {
        Octaword_fromText(&D_00771F10, &D_006D31B0);
        D_0072D1A8 = 1;
    }
    return &D_00771F10;
}
