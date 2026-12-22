#include "common.h"
#include "m2c_macros.h"

s32 func_003B8920(void *, s32);            /* static */
extern M2C_UNK (*D_00745F88)(s32, M2C_UNK);

s32 func_003B7840(void *arg0, s32 end) {
    return func_003B8920(M2C_FIELD(arg0, void **, 0x81C), end);
}
