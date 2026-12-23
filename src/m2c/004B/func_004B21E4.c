#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityHandle_assign(s32, M2C_UNK);

void func_004B21E4(void *arg0) {
    EntityHandle_assign(M2C_FIELD(arg0, void **, 4) + 0x230, 0);
    M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 4), void **, 0x22C), s8 *, 0x30) = 0;
}
