#include "common.h"
#include "m2c_macros.h"

M2C_UNK Octaword_fromText(M2C_UNK *, M2C_UNK *);
extern s8 D_0072D160;
extern M2C_UNK D_00771FB0;

/* Gives the name of the place to which the enemy belongs; empty for the flying saucer. */
M2C_UNK *enemy_MonkeyUfoEnemyPart_getPlace(void) {
    if (D_0072D160 == 0) {
        Octaword_fromText(&D_00771FB0, NULL);
        D_0072D160 = 1;
    }
    return &D_00771FB0;
}
