#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_003622A8(s32, M2C_UNK);
s32 func_0037052C(s32);

void func_0039FE58(void *arg0) {
    if (func_0037052C(M2C_FIELD(arg0, s32 *, 0x24)) & 0xFF) {
        func_003622A8(M2C_FIELD(arg0, s32 *, 0x24), 1);
    }
}
