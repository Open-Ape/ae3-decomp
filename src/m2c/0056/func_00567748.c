#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_003622A8(s32, M2C_UNK);                /* extern */
s32 func_0037052C(s32);                             /* extern */
M2C_UNK func_0041A3B0(void *);                      /* extern */
extern M2C_UNK D_006B0C40;
extern M2C_UNK D_006B10C0;

void func_00567748(void *arg0) {
    void **temp_t7;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B10C0;
    if (func_0037052C(M2C_FIELD(arg0, s32 *, 0x1C)) & 0xFF) {
        func_003622A8(M2C_FIELD(arg0, s32 *, 0x1C), 1);
    }
    temp_t7 = M2C_FIELD(arg0, void ***, 0x14);
    if (temp_t7 != NULL) {
        M2C_FIELD(*temp_t7, void (**)(void **), 4)(temp_t7);
    }
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B0C40;
    func_0041A3B0(arg0);
}
