#include "common.h"
#include "m2c_macros.h"

extern s8 D_0073F278;
extern M2C_UNK **D_0073F280;

M2C_UNK ***func_00253074(void) {
    if (D_0073F278 == 0) {
        func_00253020(&D_0073F280);
        D_0073F278 = 1;
    }
    return &D_0073F280;
}
