#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001F0328(s32);                         /* extern */
M2C_UNK func_00370560(s32, M2C_UNK *);              /* extern */
extern M2C_UNK D_006DC440;

void func_001F113C(void *arg0, s32 arg1) {
    func_00370560(arg1, &D_006DC440);
    func_001F0328(M2C_FIELD(arg0, s32 *, 0x28));
}
