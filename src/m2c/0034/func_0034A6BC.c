#include "common.h"
#include "m2c_macros.h"

M2C_UNK Octaword_fromText(M2C_UNK *, M2C_UNK *);
extern M2C_UNK D_00712330;
extern s8 D_007421E0;
extern M2C_UNK D_007421F0;

M2C_UNK *func_0034A6BC(void) {
    if (D_007421E0 == 0) {
        Octaword_fromText(&D_007421F0, &D_00712330);
        D_007421E0 = 1;
    }
    return &D_007421F0;
}
