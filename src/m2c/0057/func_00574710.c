#include "common.h"
#include "m2c_macros.h"
s32 func_0030CACC();
void **func_0030CB88();
s32 func_003161B8();

s32 func_00574710(void *arg0, s32 arg1)
{
    void **temp_t7;
    void **var_v0;

    if (M2C_FIELD(arg0, void ***, 0x10) == NULL) {
        if (M2C_FIELD(arg0, u8 *, 0x1C) != 0) {
            var_v0 = func_0030CB88(M2C_FIELD(arg0, void **, 4), 0, 0, 1);
        } else {
            var_v0 = (void **)func_0030CACC(M2C_FIELD(arg0, void **, 4), 0, 0, 0, 0);
        }
        temp_t7 = M2C_FIELD(arg0, void ***, 0x10);
        if (temp_t7 != NULL) {
            M2C_FIELD(*temp_t7, void (**)(void **), 4)(temp_t7);
        }
        M2C_FIELD(arg0, void ***, 0x10) = var_v0;
    }
    func_003161B8(arg0 + 0x10, arg1, 0, 0U);
    return 0;
}
