#include "common.h"
#include "m2c_macros.h"

f32 func_00377CB8(f32);
s32 func_0037A6A8(f32, f32, f32);

/* matching device: max.s */
static inline f32 EE_fmaxx(f32 a, f32 b) { f32 r; __asm__("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b)); return r; }
void func_005E1250(void *arg0) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f20;
    f32 temp_f2;

    if (M2C_FIELD(arg0, u8 *, 0x18C) == 0) {
        temp_f2 = M2C_FIELD(arg0, f32 *, 0x17C);
        if (temp_f2 > 0.0f) {
            temp_f1 = M2C_FIELD(arg0, f32 *, 0x184) + (temp_f2 * 0.099999994f);
            M2C_FIELD(arg0, f32 *, 0x184) = temp_f1;
            if (temp_f2 < temp_f1) {
                M2C_FIELD(arg0, f32 *, 0x184) = temp_f2;
            }
        } else {
            M2C_FIELD(arg0, f32 *, 0x184) = EE_fmaxx(temp_f2, (f32) (M2C_FIELD(arg0, f32 *, 0x184) + (temp_f2 * 0.099999994f)));
        }
        temp_f20 = M2C_FIELD(arg0, f32 *, 0x178);
        temp_f0 = temp_f20 + M2C_FIELD(arg0, f32 *, 0x184);
        M2C_FIELD(arg0, f32 *, 0x178) = temp_f0;
        M2C_FIELD(arg0, f32 *, 0x178) = func_00377CB8(temp_f0);
        if (func_0037A6A8(M2C_FIELD(arg0, f32 *, 0x180), temp_f20, M2C_FIELD(arg0, f32 *, 0x184)) != 0) {
            M2C_FIELD(arg0, _Bool *, 0x18C) = 1U;
            M2C_FIELD(arg0, f32 *, 0x17C) = 0.0f;
            M2C_FIELD(arg0, f32 *, 0x178) = (f32) M2C_FIELD(arg0, f32 *, 0x180);
        }
    } else {
        temp_f0_2 = M2C_FIELD(arg0, f32 *, 0x178) + M2C_FIELD(arg0, f32 *, 0x184);
        M2C_FIELD(arg0, f32 *, 0x178) = temp_f0_2;
        M2C_FIELD(arg0, f32 *, 0x178) = func_00377CB8(temp_f0_2);
        temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x184);
        M2C_FIELD(arg0, f32 *, 0x184) = (f32) (temp_f1_2 - (temp_f1_2 * 0.099999994f));
    }
}
