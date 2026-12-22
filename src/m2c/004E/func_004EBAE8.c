#include "common.h"
#include "m2c_macros.h"

void func_004EB7AC();                       /* static */
extern M2C_UNK D_006AE4A0;

void func_004EBAE8(void *arg0) {
    func_004EB7AC(arg0);
    M2C_FIELD(arg0, s32 *, 0x1D0) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006AE4A0;
    M2C_FIELD(arg0, s8 *, 0x1D4) = 0;
    M2C_FIELD(arg0, s32 *, 0x210) = 0;
    M2C_FIELD(arg0, s32 *, 0x210 + 4) = 0;
    M2C_FIELD(arg0, s32 *, 0x210 + 8) = 0;
    M2C_FIELD(arg0, s32 *, 0x21C) = 0;
}
