#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00325A74();                  /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
extern M2C_UNK D_006B29E8;

void func_005953E4(M2C_UNK **arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B29E8;
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x168), s8 *, 0x46) = 0;
    func_00325A74(arg0);
    func_0041A3B0(arg0);
}
