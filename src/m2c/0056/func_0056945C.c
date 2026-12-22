#include "common.h"
#include "m2c_macros.h"

s32 func_001651E4();                          /* extern */
M2C_UNK func_0016525C();             /* extern */
M2C_UNK func_003622A8();                /* extern */
s32 func_0037052C();                             /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
extern M2C_UNK D_006B0C40;
extern M2C_UNK D_006B1180;

void func_0056945C(M2C_UNK **arg0) {
    void **temp_t7;
    void *temp_s0;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B1180;
    temp_s0 = (u8 *)arg0 + 0x98;
    if (func_001651E4(temp_s0) != 0) {
        func_0016525C(temp_s0, 1);
    }
    if (func_0037052C(M2C_FIELD(arg0, s32 *, 0x9C)) & 0xFF) {
        func_003622A8(M2C_FIELD(arg0, s32 *, 0x9C), 1);
    }
    temp_t7 = M2C_FIELD(arg0, void ***, 0x10);
    if (temp_t7 != NULL) {
        M2C_FIELD(*temp_t7, void (**)(void **), 4)(temp_t7);
    }
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B0C40;
    func_0041A3B0(arg0);
}
