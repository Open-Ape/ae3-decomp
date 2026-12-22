#include "common.h"
#include "m2c_macros.h"

void D_00310CA8();                                  /* extern */
struct Name;
M2C_UNK func_00370718(M2C_UNK *, M2C_UNK *);        /* extern */
s32 func_00370810(M2C_UNK *, s32);              /* extern */
M2C_UNK func_00428B80(void (*)());                  /* extern */
extern M2C_UNK D_00706248;
extern s8 D_00741838;
extern M2C_UNK D_00741840;

s32 func_0030F318(s32 arg0) {
    if (D_00741838 == 0) {
        func_00370718(&D_00741840, &D_00706248);
        D_00741838 = 1;
        func_00428B80(D_00310CA8);
    }
    return func_00370810(&D_00741840, arg0 + 0x1E0);
}
