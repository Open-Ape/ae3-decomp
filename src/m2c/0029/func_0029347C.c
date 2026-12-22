#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_002937C4();                      /* extern */
M2C_UNK func_002A81D4();                /* extern */
M2C_UNK func_002A91D8();           /* extern */
M2C_UNK func_0042C5A8();           /* extern */
M2C_UNK func_0052A338();                     /* extern */
extern M2C_UNK D_006AFFB0;
extern M2C_UNK D_006F0AC0;
extern M2C_UNK D_006F0AD0;

void func_0029347C(void *arg0, M2C_UNK *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    void *temp_s0;

    func_0052A338(arg0, arg5, arg2, arg3, arg4);
    M2C_FIELD(arg0, s32 *, 0x140) = 0;
    M2C_FIELD(arg0, s32 *, 0x144) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006AFFB0;
    func_0042C5A8(arg0 + 0x18, arg1);
    temp_s0 = M2C_FIELD((arg5), void **, 0x114);
    func_002A91D8(temp_s0, &D_006F0AC0);
    func_002A91D8(temp_s0, &D_006F0AD0);
    func_002A81D4(M2C_FIELD(temp_s0, s32 *, 4), 0);
    func_002937C4(arg0);
}
