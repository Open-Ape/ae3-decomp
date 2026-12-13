#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00356708(void *, f32, f32);
s32 func_0033CD88(void *, M2C_UNK);

s32 func_00595E0C(void *arg0) {
    void *temp_s0;
    s32 temp_t7;

    temp_s0 = M2C_FIELD(arg0, void **, 0x20);
    temp_t7 = M2C_FIELD(arg0, s32 *, 0x38) - 1;
    M2C_FIELD(arg0, s32 *, 0x38) = temp_t7;
    if (temp_t7 == 0) {
        f32 second = -3.1415923f;
        func_00356708(temp_s0 + 0x10, 10.471973f, second);
        return func_0033CD88(temp_s0, 8);
    }
    return 0;
}
