#include "m2c_ee_packed.h"
#include "common.h"
#include "m2c_macros.h"

f32 func_00271EAC();
void func_0030FE88();
void func_0031495C();
void func_00314AE0();
void **func_00316C64();
f32 logf(f32);
extern M2C_UNK D_006B0EE0;

/* matching device: allow scalar inputs to ppacw */
#define EE_ppacw(a, b) m2c_ee_ppacw_bits(a, b)

/* matching device: force addresses to registers for the member and object loads. */
void func_0055F628(void *arg0, void *arg1, void *arg2) {
    f32 temp_f0;
    void **temp_s0_3;
    void **temp_t7;
    void *temp_s0;
    void *temp_s0_2;
    void *temp_t6;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B0EE0;
    temp_s0 = arg0 + 0x1C;
    M2C_FIELD(arg0, void ***, 8) = NULL;
    M2C_FIELD(arg0, void **, 4) = arg1;
    M2C_FIELD(arg0, void **, 0x10) = arg2;
    M2C_FIELD(arg0, _Bool *, 0x18) = (s8) (arg2 == NULL);
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    M2C_FIELD(arg0, s32 *, 0x14) = 0;
    func_0031495C(temp_s0);
    M2C_FIELD(arg0, f32 *, 0x20) = 20.0f;
    M2C_FIELD(arg0, f32 *, 0x24) = logf(20.0f);
    M2C_FIELD(arg0, s32 *, 0x2C) = 0;
    temp_t6 = M2C_FIELD(arg0, void **, 0x10);
    M2C_FIELD(arg0, f32 *, 0x28) = 3.0f;
    if (temp_t6 != NULL) {
        if (M2C_FIELD(temp_t6, s32 *, 0x4C) != 0) {
            func_00314AE0(temp_s0, M2C_FIELD(temp_t6, s32 *, 0x48));
            temp_s0_2 = M2C_FIELD(arg1, void **, 0x14);

            temp_f0 = func_00271EAC() * 20.0f;
            /* matching device: keep the upper pair in t6 before combining both pairs. */
            register s128 zw asm("t6") = EE_ppacw(0, temp_f0);

            s128 xy = EE_ppacw(temp_f0, temp_f0);
            M2C_FIELD(temp_s0_2, s128 *, 0x80) = EE_ppacw(zw, xy);
            temp_s0_3 = func_00316C64(arg1, arg0 + 0x10, 0);
            temp_t7 = M2C_FIELD(arg0, void ***, 8);
            if (temp_t7 != NULL) {
                M2C_FIELD(*temp_t7, void (**)(void **), 4)(temp_t7);
            }
            M2C_FIELD(arg0, void ***, 8) = temp_s0_3;
        }
    }
    func_0030FE88(arg1);
    M2C_FIELD(M2C_FIELD(arg1, void **, 0x14), _Bool *, 0x176) = 0;
}
