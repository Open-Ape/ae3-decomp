#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001043E8(void *, s32, M2C_UNK);        /* extern */
void *func_0020B130(s32);                           /* extern */
extern M2C_UNK (*D_006A3568)();

void func_00450D80(void *arg0) {
    s32 temp_s0;

    temp_s0 = arg0 + 0x10;
    if (func_0020B130(temp_s0) != NULL) {
        func_001043E8(func_0020B130(temp_s0), M2C_FIELD(arg0, s32 *, 0x34), 1);
    }
}
