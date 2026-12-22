#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00349B2C(s32, M2C_UNK *);              /* extern */
extern M2C_UNK D_00710918;

void func_005A9A50(void *arg0) {
    func_00349B2C(M2C_FIELD(arg0, s32 *, 0x20) + 0x3D0, &D_00710918);
}
