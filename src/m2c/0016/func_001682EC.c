#include "common.h"
#include "m2c_macros.h"

s32 func_0042C44C();            /* extern */
extern M2C_UNK D_006CDCE0;
extern M2C_UNK D_006CDCF0;
extern M2C_UNK D_006CDD28;

s32 func_001682EC(M2C_UNK *name) {
    if (func_0042C44C(name, &D_006CDCE0) == 0) return 0;
    if (func_0042C44C(name, &D_006CDD28) == 0) return 2;
    if (func_0042C44C(name, &D_006CDCF0) == 0) return 3;
    return 1;
}
