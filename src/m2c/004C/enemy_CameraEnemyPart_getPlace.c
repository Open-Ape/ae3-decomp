#include "common.h"
#include "m2c_macros.h"

M2C_UNK Octaword_fromText(M2C_UNK *, M2C_UNK *);
extern s8 D_0072CBB0;
extern M2C_UNK D_00771EF0;

/* Returns a shared empty place identifier, initializing it on the first request. */
M2C_UNK *enemy_CameraEnemyPart_getPlace(void) {
    if (D_0072CBB0 == 0) {
        Octaword_fromText(&D_00771EF0, NULL);
        D_0072CBB0 = 1;
    }
    return &D_00771EF0;
}
