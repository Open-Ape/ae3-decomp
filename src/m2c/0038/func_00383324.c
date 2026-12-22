#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK *D_006999F8;

s32 func_00383324(void) {
    return M2C_FIELD(D_006999F8, s32 *, 4) > 0;
}
