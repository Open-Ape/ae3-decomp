#include "common.h"
#include "m2c_macros.h"

M2C_UNK Octaword_fromText(M2C_UNK *, M2C_UNK *);
extern s8 D_0072D310;
extern M2C_UNK D_00771E70;

M2C_UNK *func_004C3C70(void) {
    if (D_0072D310 == 0) {
        Octaword_fromText(&D_00771E70, NULL);
        D_0072D310 = 1;
    }
    return &D_00771E70;
}
