#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
M2C_UNK func_004C599C(M2C_UNK **);                  /* extern */
M2C_UNK func_004C59CC(M2C_UNK *, s32, M2C_UNK);     /* extern */
extern M2C_UNK **D_00698020;

void func_0036439C(void) {
    M2C_UNK **temp_s0;

    temp_s0 = D_00698020;
    if (temp_s0 == NULL) {
        return;
    }
    func_004C59CC(M2C_FIELD(temp_s0, M2C_UNK **, 0), M2C_FIELD(temp_s0, s32 *, 4), 0);
    func_004C599C(temp_s0);
    func_0041A3B0(temp_s0);
}
