#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK **D_006939C8;

void func_002BFCD8(void) {
    if (D_006939C8 != NULL) {
        M2C_FIELD(D_006939C8, s32 *, 0x10) = 1;
    }
}
