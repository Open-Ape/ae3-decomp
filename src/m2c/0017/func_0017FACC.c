#include "common.h"
#include "m2c_macros.h"

#include "mmi.h"
s128 func_00187F68(void *, void *, f32);
int func_0018B5E8();
void func_00276538();
void func_0027655C();
extern f32 D_00635488;

s32 func_0017FACC(void *arg0, void *arg1) {
    s128 sp0;
    s128 sp10;
    f32 temp_f12;
    f32 temp_f21;
    s128 temp_v0;
    s128 temp_v0_2;
    void *temp_t6;

    temp_f12 = M2C_FIELD(arg0, f32 *, 0xC);
    if (temp_f12 == 0.0f) {
        func_00276538(M2C_FIELD(arg0, void **, 4), M2C_FIELD(arg0, s128 *, 0x10));
        func_0027655C(M2C_FIELD(arg0, void **, 4), M2C_FIELD(arg0, s128 *, 0x20));
        goto block_2;
    }
    temp_t6 = M2C_FIELD(arg0, void **, 4);
    temp_f21 = temp_f12 * D_00635488;
    sp0 = M2C_FIELD(temp_t6, s128 *, 0x50);
    sp10 = M2C_FIELD(temp_t6, s128 *, 0x70);
    if (M2C_FIELD(arg0, f32 *, 0x30) != 0.0f) {
        temp_v0 = func_00187F68(&sp0, arg0 + 0x10, temp_f21);
        sp0 = temp_v0;
        func_00276538(M2C_FIELD(arg0, void **, 4), temp_v0);
        s128 key = M2C_FIELD(arg0, s128 *, 0x10);
        /* matching device: fetch the target before reloading the interpolated value. */
        asm("" : "+r"(key) : : "memory");
        s128 val = sp0;

        if (EQ128(val, key) != 0) {
            M2C_FIELD(arg0, f32 *, 0x30) = 0.0f;
        }
    }
    if (M2C_FIELD(arg0, f32 *, 0x34) != 0.0f) {
        temp_v0_2 = func_00187F68(&sp10, arg0 + 0x20, temp_f21);
        sp10 = temp_v0_2;
        func_0027655C(M2C_FIELD(arg0, void **, 4), temp_v0_2);
        s128 key = M2C_FIELD(arg0, s128 *, 0x20);
        /* matching device: fetch the target before reloading the interpolated value. */
        asm("" : "+r"(key) : : "memory");
        s128 val = sp10;

        if (EQ128(val, key) != 0) {
            M2C_FIELD(arg0, f32 *, 0x34) = 0.0f;
        }
    }
    if (M2C_FIELD(arg0, f32 *, 0x30) == 0.0f) {
        if (M2C_FIELD(arg0, f32 *, 0x34) == 0.0f) {
block_2:
            func_0018B5E8(arg1, 2);
        }
    }
    return 0;
}
