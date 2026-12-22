#include "common.h"
#include "m2c_macros.h"

s32 (***func_0032161C())(M2C_UNK);                  /* extern */
M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
extern M2C_UNK D_006B2A18;

void func_00331280(M2C_UNK **arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B2A18;
    func_0041A3B0(M2C_FIELD(arg0, M2C_UNK ***, 0x3C));
    func_00324648(arg0);
    func_0041A3B0(arg0);
}
