#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0024D358(M2C_UNK **);                  /* extern */
M2C_UNK func_0036EDE8(s32);                         /* extern */
M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
extern M2C_UNK D_006AD648;

void func_004CE380(M2C_UNK **arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006AD648;
    func_0036EDE8(M2C_FIELD(arg0, s32 *, 0xC));
    func_0024D358(arg0);
    func_0041A3B0(arg0);
}
