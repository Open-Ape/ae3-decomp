#include "common.h"
#include "m2c_macros.h"

M2C_UNK _ZdlPv(s32);                                /* extern */
M2C_UNK func_0020BC3C(s32, M2C_UNK, f32);           /* extern */
s32 func_003216BC();                                /* extern */
M2C_UNK func_003622A8(s32, M2C_UNK);                /* extern */
M2C_UNK func_0039B0E4(s32);                         /* extern */
M2C_UNK func_0039B708(void *);                      /* extern */
M2C_UNK func_0039CD40(void *, M2C_UNK);             /* extern */
M2C_UNK func_003A5FF4();                            /* extern */
M2C_UNK func_003A6A98(void *, s128);                /* extern */

void func_0039E304(void *arg0) {
    s32 temp_s0;
    s32 temp_v0;
    s32 var_s0;
    void *temp_a0;

    M2C_FIELD(arg0, s8 *, 0x8D4) = 0;
    func_003A5FF4();
    temp_v0 = func_003216BC();
    if (temp_v0 != 0) {
        func_0020BC3C(temp_v0, 0, 2.0f);
    }
    temp_s0 = M2C_FIELD(arg0, s32 *, 0x998);
    if (temp_s0 != 0) {
        func_0039B0E4(temp_s0);
        _ZdlPv(temp_s0);
    }
    M2C_FIELD(arg0, s32 *, 0x998) = 0;
    var_s0 = 0;
    func_0039CD40(arg0, 1);
    func_003A6A98(arg0, M2C_FIELD(arg0, s128 *, 0x9B0));
    do {
        temp_a0 = arg0 + (var_s0 * 0x70);
        var_s0 += 1;
        func_0039B708(temp_a0 + 0xA60);
    } while (var_s0 < 7);
    func_003622A8(M2C_FIELD(arg0, s32 *, 0xD70), 1);
}
