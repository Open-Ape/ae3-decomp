#include "common.h"
#include "m2c_macros.h"
void func_0030FFD0(void *, s32);
void func_003167E0(void **, s32);
s32 func_0030CACC(s32, s32, s32, s32, s32);
s32 func_003161B8();

s32 func_0055E5CC(void *arg0, s32 arg1)
{
    void **temp_t7;
    void **var_v0;

    if (M2C_FIELD(arg0, void ***, 0x10) == NULL) {
        void *owner = M2C_FIELD(arg0, void **, 4);
        func_0030FFD0(owner, 0);
        func_003167E0(M2C_FIELD(owner, void ***, 0x20), 0);
        var_v0 = (void **)func_0030CACC((s32)owner, 0, M2C_FIELD(arg0, s32 *, 0x18),
                                        M2C_FIELD(arg0, s32 *, 0x1C), 0);
        temp_t7 = M2C_FIELD(arg0, void ***, 0x10);
        if (temp_t7 != NULL) {
            M2C_FIELD(*temp_t7, void (**)(void **), 4)(temp_t7);
        }
        M2C_FIELD(arg0, void ***, 0x10) = var_v0;
    }
    func_003161B8(arg0 + 0x10, arg1, 0, 0U);
    return 0;
}
