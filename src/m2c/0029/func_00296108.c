#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001F0268(s32);                         /* extern */
s32 func_003704E8(s32);                             /* extern */
s32 func_0037052C(s32);                             /* extern */
M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
extern M2C_UNK D_006AFF68;
extern M2C_UNK D_006AFFC8;

void func_00296108(M2C_UNK **arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006AFF68;
    if (func_0037052C(M2C_FIELD(arg0, s32 *, 0x140)) & 0xFF) {
        func_001F0268(func_003704E8(M2C_FIELD(arg0, s32 *, 0x140)));
    }
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006AFFC8;
    func_0041A3B0(arg0);
}
