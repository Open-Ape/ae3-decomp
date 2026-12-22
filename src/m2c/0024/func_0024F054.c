#include "common.h"

#include "m2c_macros.h"
s32 func_0024EFCC();
s32 func_0024F010();
void func_0048C118();

s32 func_0024F054(void *arg0, s32 arg1) {
    s32 sp0;
    s32 *temp_a1;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 var_s1;
    void *temp_a0;
    void *temp_t6;

    sp0 = arg1;
    temp_v0 = func_0024EFCC(arg0, arg1);
    var_s1 = temp_v0;
    if (temp_v0 < 0) {
        temp_v0_2 = func_0024F010(arg0);
        var_s1 = temp_v0_2;
        if (temp_v0_2 >= 0) {
            s32 one = 1;
            temp_t6 = M2C_FIELD(arg0, u8 **, 0x34) + (temp_v0_2 * 0xC);
            /* matching device: preserve the neighboring load and store order. */
            while (0) {}
            M2C_FIELD(temp_t6, s32 *, 0) = sp0;
            M2C_FIELD(temp_t6, s32 *, 4) = one;
            M2C_FIELD(temp_t6, s32 *, 8) = one;
        } else {
            temp_a1 = M2C_FIELD(arg0, s32 **, 0x1C);
            if (temp_a1 != (s32 *)M2C_FIELD(arg0, s32 *, 0x20)) {
                if (temp_a1 != NULL) {
                    *temp_a1 = sp0;
                }
                M2C_FIELD(arg0, s32 **, 0x1C) = (s32 *) (temp_a1 + 1);
            } else {
                func_0048C118(arg0 + 0x18, temp_a1, &sp0);
            }
        }
    } else {
        temp_a0 = (void *)((temp_v0 * 0xC) + M2C_FIELD(arg0, s32 *, 0x34));
        if (M2C_FIELD(temp_a0, s32 *, 8) == 4) {
            M2C_FIELD(temp_a0, s32 *, 8) = 3;
        }
        M2C_FIELD(temp_a0, s32 *, 4) = (s32) (M2C_FIELD(temp_a0, s32 *, 4) + 1);
    }
    return var_s1;
}
