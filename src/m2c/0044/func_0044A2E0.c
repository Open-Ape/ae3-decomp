#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001043E8(void *, s32, M2C_UNK);        /* extern */
M2C_UNK func_0010CD14(s32);                         /* extern */
extern M2C_UNK (*D_006A3568)();

void func_0044A2E0(void *arg0) {
    func_0010CD14(arg0 + 0x6C0);
    func_001043E8(arg0, 0, 1);
}
