#include "common.h"
#include "m2c_macros.h"
void func_00168D1C(f32);
void func_0028419C();
void **func_00352868(void *);
void func_00353694(void *);

void func_0034FC94(void *arg0) {
    f32 temp_f20;
    void *temp_s0;
    void *temp_s0_2;
    void *temp_t6;

    temp_s0 = M2C_FIELD(arg0, void **, 0x20);
    func_00353694(M2C_FIELD(temp_s0, void **, 0x40C));
    temp_t6 = M2C_FIELD(temp_s0, void **, 0x40C);
    if (M2C_FIELD(temp_t6, s32 *, 8) != 0) {
        temp_f20 = M2C_FIELD(arg0, f32 *, 0x134);
        temp_s0_2 = *(void **)((M2C_FIELD(temp_t6, s32 *, 0x1C) * 4) + M2C_FIELD(temp_t6, s32 *, 4));
        if (func_00352868(temp_s0_2) != NULL) {
            if (M2C_FIELD(temp_s0_2, s32 *, 0x70) != 1) {
                func_00168D1C(temp_f20);
            }
        }
        func_0028419C();
    }
}
