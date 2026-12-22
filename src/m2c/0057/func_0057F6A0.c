#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0020B498();                            /* extern */
M2C_UNK func_0031CA40(void *);                      /* extern */
void func_0057FB78(void *arg0);                     /* static */
extern M2C_UNK D_006B1A08;

void func_0057F6A0(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    func_0020B498(arg0, arg1);
    M2C_FIELD(arg0, s32 *, 0x94) = arg2;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B1A08;
    func_0057FB78(arg0 + 0xA0);
    M2C_FIELD(arg0, s32 *, 0x8C) = arg3;
    M2C_FIELD(arg0, s32 *, 0x408) = 0;
    M2C_FIELD(arg0, s32 *, 0x40C) = 0;
    M2C_FIELD(arg0, s8 *, 0x420) = 0;
    M2C_FIELD(arg0, s8 *, 0x421) = 0;
    func_0031CA40(arg0);
}
