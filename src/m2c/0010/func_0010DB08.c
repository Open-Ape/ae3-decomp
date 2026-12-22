#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0044E550(M2C_UNK **, s32);             /* extern */
extern M2C_UNK **D_00630280;

void func_0010DB08(s32 arg0) {
    if (D_00630280 != NULL) {
        func_0044E550(D_00630280, arg0 + 0x10);
    }
}
