#include "common.h"
#include "m2c_macros.h"

M2C_UNK Octaword_fromText(M2C_UNK *, M2C_UNK *);
extern M2C_UNK D_006D2928;
extern s8 D_0072C930;
extern M2C_UNK D_00771ED0;

/* Returns the cached zak_kiz_cam type identifier, creating it on the first request. */
M2C_UNK *enemy_CameraEnemyPart_getType(void) {
    if (D_0072C930 == 0) {
        Octaword_fromText(&D_00771ED0, &D_006D2928);
        D_0072C930 = 1;
    }
    return &D_00771ED0;
}
