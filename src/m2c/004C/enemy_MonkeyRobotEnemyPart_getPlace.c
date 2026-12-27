#include "common.h"
#include "m2c_macros.h"

M2C_UNK Octaword_fromText(M2C_UNK *, M2C_UNK *);
extern s8 D_0072D120;
extern M2C_UNK D_00771F70;

/* Returns a shared empty place name, creating it on the first request. */
M2C_UNK *enemy_MonkeyRobotEnemyPart_getPlace(void) {
    if (D_0072D120 == 0) {
        Octaword_fromText(&D_00771F70, NULL);
        D_0072D120 = 1;
    }
    return &D_00771F70;
}
