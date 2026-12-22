#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006D2938;
extern M2C_UNK D_006D2940;

M2C_UNK *func_004C439C(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x7D4) == 0) {
        return &D_006D2940;
    }
    return &D_006D2938;
}
