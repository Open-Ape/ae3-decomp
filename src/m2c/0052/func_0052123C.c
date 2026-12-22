#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
void func_00521EF0(s32 arg1, s32);                  /* static */
extern M2C_UNK D_006AE290;
extern M2C_UNK D_006AF948;

void func_0052123C(M2C_UNK **arg0) {
    s32 temp_t6;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006AF948;
    temp_t6 = M2C_FIELD(arg0, s32 *, 0xC);
    func_00521EF0(temp_t6, (s32) (M2C_FIELD(arg0, s32 *, 0x14) - temp_t6) >> 2);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006AE290;
    func_0041A3B0(arg0);
}
