#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00252C38(s32);                         /* extern */
s32 func_00252E1C();                                /* extern */
M2C_UNK func_002801EC(s32, s32);                    /* extern */
s32 func_00281870();                                /* extern */
s32 func_00281994(s32);                             /* extern */
M2C_UNK func_005D3DEC(void *);                      /* extern */
extern M2C_UNK D_006A2E98;
extern M2C_UNK D_006B4C48;

void func_005D4358(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B4C48;
    func_00252C38(func_00252E1C());
    func_002801EC(func_00281994(func_00281870()), M2C_FIELD(arg0, s32 *, 0x180));
    func_005D3DEC(arg0 + 0x58);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006A2E98;
}
