#include "common.h"
#include "m2c_macros.h"

s32 func_0036EDAC(s32, M2C_UNK *, M2C_UNK *);       /* extern */
M2C_UNK func_0036EDE8(s32);                         /* extern */
extern M2C_UNK D_006E9F70;
extern M2C_UNK D_006E9F98;

void func_00239978(void *arg0, s32 arg1) {
    func_0036EDE8(M2C_FIELD(arg0, s32 *, 4));
    M2C_FIELD(arg0, s32 *, 0xC) = arg1;
    M2C_FIELD(arg0, s32 *, 4) = func_0036EDAC(arg1 * 0x30, &D_006E9F98, &D_006E9F70);
}
