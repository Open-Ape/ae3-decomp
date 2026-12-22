#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0018AA4C(s32);                         /* extern */
M2C_UNK func_00275C90(void *);                      /* extern */
M2C_UNK func_0041A3B0(void *);                      /* extern */
extern M2C_UNK D_006AA8B0;
extern M2C_UNK D_006ACFE8;

void func_001B98B8(void *arg0) {
    s32 temp_t7;
    void *temp_s0;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006ACFE8;
    temp_s0 = M2C_FIELD(arg0, void **, 8);
    if (temp_s0 != NULL) {
        func_00275C90(temp_s0);
        func_0041A3B0(temp_s0);
    }
    temp_t7 = M2C_FIELD(arg0, s32 *, 0xC);
    if (temp_t7 != 0) {
        func_0018AA4C(temp_t7);
    }
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006AA8B0;
    func_0041A3B0(arg0);
}
