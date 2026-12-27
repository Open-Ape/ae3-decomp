#include "common.h"
#include "m2c_macros.h"

M2C_UNK Octaword_fromText(M2C_UNK *, M2C_UNK *);
extern s8 D_0072CF78;
extern M2C_UNK D_00771F30;

/* Returns a shared empty place name, initializing it on the first request. */
M2C_UNK *PowerLoaderEnemyPart_getPlace(void) {
    if (D_0072CF78 == 0) {
        Octaword_fromText(&D_00771F30, NULL);
        D_0072CF78 = 1;
    }
    return &D_00771F30;
}
