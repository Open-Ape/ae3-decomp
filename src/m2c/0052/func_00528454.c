#include "common.h"
#include "m2c_macros.h"

void func_0038D9CC();
void func_0038DBF8(s32, f32, u8);
void func_0038EFC8(s32, f32);

void func_00528454(void *arg0, f32 fparg0) {
    f32 temp_f1;
    f32 temp_f1_2;
    f32 var_f0;

    func_0038D9CC(M2C_FIELD(arg0, s32 *, 0), 8);
    func_0038DBF8(M2C_FIELD(arg0, s32 *, 0), fparg0, 0);
    func_0038EFC8(M2C_FIELD(arg0, s32 *, 0), M2C_FIELD(arg0, f32 *, 4));
    temp_f1 = M2C_FIELD(arg0, f32 *, 4);
    var_f0 = M2C_FIELD(arg0, f32 *, 8);
    if (var_f0 <= temp_f1) {
        M2C_FIELD(arg0, f32 *, 4) = var_f0;
    } else {
        M2C_FIELD(arg0, f32 *, 4) = temp_f1 + 1.0f;
    }
    func_0038D9CC(M2C_FIELD(arg0, s32 *, 0xC), 8);
    func_0038DBF8(M2C_FIELD(arg0, s32 *, 0xC), fparg0, 0);
    func_0038EFC8(M2C_FIELD(arg0, s32 *, 0xC), M2C_FIELD(arg0, f32 *, 0x10));
    temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x10);
    if (M2C_FIELD(arg0, f32 *, 0x14) <= temp_f1_2) {
        M2C_FIELD(arg0, f32 *, 0x10) = 0.0f;
    } else {
        M2C_FIELD(arg0, f32 *, 0x10) = (f32) (temp_f1_2 + 1.0f);
    }
}
