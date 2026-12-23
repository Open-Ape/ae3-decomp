#include "common.h"
#include "m2c_macros.h"

M2C_UNK Octaword_fromText(M2C_UNK *, M2C_UNK);
extern s8 D_0072CE80;
extern M2C_UNK D_00771E30;

M2C_UNK *func_004B34AC(void) {
    if (D_0072CE80 == 0) {
        Octaword_fromText(&D_00771E30, 0);
        D_0072CE80 = 1;
    }
    return &D_00771E30;
}
