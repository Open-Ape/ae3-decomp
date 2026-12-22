#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00378190();                            /* extern */
M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
extern M2C_UNK D_006B5420;

void func_005E1F30(M2C_UNK **arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B5420;
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x14), s32 *, 0x1A0) = 0;
    func_00378190(arg0);
    func_0041A3B0(arg0);
}
