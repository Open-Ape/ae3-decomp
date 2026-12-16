#include "common.h"
#include "m2c_macros.h"
M2C_UNK func_0038DC78(s32, s32, M2C_UNK, f32);
void func_0038DEB0(s32, s32, M2C_UNK, f32, f32, f32);
void func_0038E17C();
s32 func_0038E4E0(void **, s32);

void func_0038DB5C(s32 arg0, s32 arg1, f32 fparg0) {
    f32 var_f20;
    s32 var_s0;
    s32 var_s1;
    void *temp_v0;

    var_f20 = fparg0;
    var_s0 = arg0;
    var_s1 = arg1;
    temp_v0 = (void *)func_0038E4E0((void **)arg0, arg1);
    if (var_f20 > 1.0f) {
        func_0038E17C(var_s0, var_s1, 4);
    } else {
        func_0038E17C(var_s0, var_s1, M2C_FIELD(temp_v0, u8 *, 0xAD));
    }
    func_0038DC78(var_s0, var_s1, 0, var_f20);
    func_0038DEB0(var_s0, var_s1, 1, var_f20, var_f20, var_f20);
}
