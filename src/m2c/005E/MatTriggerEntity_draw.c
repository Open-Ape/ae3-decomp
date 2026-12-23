#include "common.h"
#include "m2c_macros.h"

f64 fptodp(f32);
f32 func_0023CAC8();
f32 func_0023CAE8();
void func_0037A598(s128, const void *, ...);
extern M2C_UNK D_007196E8;
extern M2C_UNK D_00719738;

void MatTriggerEntity_draw(void *arg0) {
    s128 temp_s0;
    f64 temp_s1;
    s32 temp_s3;
    u8 temp_s2;

    temp_s3 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x70), s32 *, 0xFC);
    if (temp_s3 != 0) {
        temp_s0 = M2C_FIELD(arg0, s128 *, 0x30);
        temp_s2 = M2C_FIELD(arg0, u8 *, 0x5C);
        temp_s1 = fptodp(func_0023CAC8(temp_s3, 0));
        func_0037A598(temp_s0, &D_007196E8, arg0 + 0x190, temp_s2, arg0 + 0xA0, arg0 + 0x80, temp_s1, fptodp(func_0023CAE8(temp_s3, 0)));
        return;
    }
    func_0037A598(M2C_FIELD(arg0, s128 *, 0x120), &D_00719738);
}
