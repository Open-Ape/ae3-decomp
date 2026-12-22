#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00344534(s32, M2C_UNK);                /* extern */
extern s8 D_00697218;

void func_003392C4(void *arg0) {
    D_00697218 = 1;
    func_00344534(M2C_FIELD(arg0, s32 *, 0x6C), 0);
}
