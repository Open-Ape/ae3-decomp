#include "common.h"
#include "m2c_macros.h"

M2C_UNK Octaword_fromText(M2C_UNK *, M2C_UNK *);
extern M2C_UNK D_006D4780;
extern s8 D_0072CE90;
extern M2C_UNK D_00771F50;

/* Returns the cached zak_srb_nrm type name, building it on the first request. */
M2C_UNK *enemy_MonkeyRobotEnemyPart_getType(void) {
    if (D_0072CE90 == 0) {
        Octaword_fromText(&D_00771F50, &D_006D4780);
        D_0072CE90 = 1;
    }
    return &D_00771F50;
}
