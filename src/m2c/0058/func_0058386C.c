#include "common.h"
#include "m2c_macros.h"

s32 func_0033CE9C(void *, M2C_UNK);                 /* extern */
s32 func_003439A0(void *, M2C_UNK);                 /* extern */
M2C_UNK func_003451C0(void *, M2C_UNK, f32);        /* extern */

s32 func_0058386C(void *arg0) {
    void *temp_s0;
    void *temp_t6;

    temp_s0 = M2C_FIELD(arg0, void **, 0x20);
    if (func_003439A0(temp_s0, 4) == 0) {
        return func_0033CE9C(temp_s0, 1);
    }
    func_003451C0(temp_s0, 1, 5.2359867f);
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x2C), s8 *, 0xC8) = 0;
    temp_t6 = M2C_FIELD(arg0, void **, 0x2C);
    M2C_FIELD(temp_t6, f32 *, 0xD4) = 6.0f;
    M2C_FIELD(temp_t6, s128 *, 0xA0) = (s128) M2C_FIELD(temp_s0, s128 *, 0xE0);
    return 0;
}
