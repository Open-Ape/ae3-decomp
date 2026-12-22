#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0034C9A8();                            /* extern */
void func_0059C4D0(); /* static */
extern M2C_UNK D_006B2F90;

void func_0059C400(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    func_0034C9A8(arg0, arg1);
    M2C_FIELD(arg0, s32 *, 0x1CC) = (s32) (arg5);
    M2C_FIELD(arg0, s32 *, 0x1D8) = (s32) (arg6);
    M2C_FIELD(arg0, s32 *, 0x1DC) = (s32) (arg7);
    M2C_FIELD(arg0, s16 *, 0x1B0) = -1;
    M2C_FIELD(arg0, s16 *, 0x1B2) = -1;
    M2C_FIELD(arg0, s32 *, 0x1B4) = 0;
    M2C_FIELD(arg0, s32 *, 0x1B8) = 0;
    M2C_FIELD(arg0, s32 *, 0x1BC) = 0;
    M2C_FIELD(arg0, s32 *, 0x1C0) = 0;
    M2C_FIELD(arg0, s32 *, 0x1C4) = 0;
    M2C_FIELD(arg0, s32 *, 0x1C8) = 0;
    M2C_FIELD(arg0, s32 *, 0x1E0) = 0;
    M2C_FIELD(arg0, s32 *, 0x1E4) = 0;
    M2C_FIELD(arg0, s32 *, 0x1E8) = 0;
    M2C_FIELD(arg0, s32 *, 0x1EC) = 0;
    M2C_FIELD(arg0, s32 *, 0x1F0) = 0;
    M2C_FIELD(arg0, s32 *, 0x1F4) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B2F90;
    func_0059C4D0(arg0, arg2, arg3, (arg4));
}
