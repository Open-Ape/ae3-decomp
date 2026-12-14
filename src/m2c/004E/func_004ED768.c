#include "common.h"
#include "m2c_macros.h"

static inline f32 fmin_asm(f32 a, f32 b) { f32 r; __asm__("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b)); return r; }
M2C_UNK func_002889A8(void *, f32, f32, f32, f32);

void func_004ED768(void *arg0) {
    f32 temp_f0;
    f32 temp_f12;
    f32 temp_f13;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f3;
    f32 temp_f4;
    void *temp_t7;

    temp_f12 = M2C_FIELD(arg0, f32 *, 0xC);
    temp_f13 = M2C_FIELD(arg0, f32 *, 0x14);
    func_002889A8(M2C_FIELD(arg0, void **, 4), temp_f12, temp_f13, 1.0f - temp_f12, 1.0f - temp_f13);
    temp_f0 = M2C_FIELD(arg0, f32 *, 0xC);
    temp_f1 = M2C_FIELD(arg0, f32 *, 0x18);
    temp_t7 = M2C_FIELD(arg0, void **, 4);
    M2C_FIELD(temp_t7, f32 *, 0x64) = temp_f0;
    M2C_FIELD(temp_t7, f32 *, 0x68) = temp_f1;
    M2C_FIELD(temp_t7, f32 *, 0x6C) = (f32) (1.0f - temp_f0);
    M2C_FIELD(temp_t7, f32 *, 0x70) = (f32) (1.0f - temp_f1);
    temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x14);
    temp_f4 = M2C_FIELD(arg0, f32 *, 0xC);
    M2C_FIELD(arg0, f32 *, 0x18) = temp_f1_2;
    M2C_FIELD(arg0, f32 *, 0x10) = temp_f4;
    temp_f3 = fmin_asm(0.49f, temp_f1_2 + ((0.49f - temp_f1_2) * 0.3333333f));
    M2C_FIELD(arg0, f32 *, 0x14) = temp_f3;
    if (temp_f3 >= 0.48f) {
        M2C_FIELD(arg0, f32 *, 0xC) = fmin_asm(0.48f, temp_f4 + ((0.48f - temp_f4) * 0.0625f));
    }
}
