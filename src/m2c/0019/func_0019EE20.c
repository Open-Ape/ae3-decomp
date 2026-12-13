#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0017F138(void *, f32);                 /* extern */
M2C_UNK func_0018B5E8(void *, M2C_UNK);             /* extern */

s32 func_0019EE20(void *arg0) {
    void *temp_t7;

    temp_t7 = M2C_FIELD(arg0, void **, 4);
    M2C_FIELD(temp_t7, s32 *, 0x5BC) = 0;
    func_0017F138(temp_t7 + 0x59C, 0.5f);
    func_0018B5E8(M2C_FIELD(arg0, void **, 4) + 0x5C0, 3);
    if (M2C_FIELD(arg0, f32 *, 8) > 0.0f) {
        M2C_FIELD(arg0, f32 *, 0xC) = (f32) (M2C_FIELD(arg0, f32 *, 0xC) + (M2C_FIELD(M2C_FIELD(arg0, void **, 4), f32 *, 0x340) * 0.5f));
    }
    M2C_FIELD(arg0, f32 *, 8) = 0.5f;
    return 0;
}
