#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0036EDE8(s32);                         /* extern */
extern M2C_UNK D_006A2E98;
extern M2C_UNK D_006B42B0;

void func_005BBC70(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B42B0;
    func_0036EDE8(M2C_FIELD(arg0, s32 *, 0x8C));
    func_0036EDE8(M2C_FIELD(arg0, s32 *, 0x90));
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006A2E98;
}
