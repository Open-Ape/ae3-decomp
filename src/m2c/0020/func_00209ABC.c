#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0020B498();                            /* extern */
extern M2C_UNK D_006ADB08;

void func_00209ABC(void *arg0, void *arg1) {
    func_0020B498(arg0, arg1);
    M2C_FIELD(arg0, s32 *, 0x94) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006ADB08;
}
