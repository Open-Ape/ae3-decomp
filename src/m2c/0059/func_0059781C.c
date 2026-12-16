#include "common.h"
#include "m2c_macros.h"

void func_0031BD94(void *, f32, f32);
void func_0031C314();
/* The caller passes the full sequence number in a3. */
u8 *func_00333A2C(void *, s32, void *, s64, f32, f32);
f32 func_00344DC4();
void func_0035383C(void *, f32);
extern f32 D_00635484;
extern void *D_006971D8;
extern s32 D_00697CF8;
extern s64 D_006A2F28;

s32 func_0059781C(void *arg0) {
    u8 sp[0x10] __attribute__((aligned(16)));
    f32 temp_f0;
    f32 temp_f20;
    s32 temp_t4;
    s32 temp_t7;
    s64 temp_t5, id;
    void *temp_s1;
    void *temp_v0;

    temp_s1 = M2C_FIELD(arg0, void **, 0x20);
    temp_t7 = M2C_FIELD(arg0, s32 *, 0xB0) - 1;
    M2C_FIELD(arg0, s32 *, 0xB0) = temp_t7;
    if (temp_t7 == 0) {
        temp_t4 = M2C_FIELD(arg0, s32 *, 0x3C);
        id = D_006A2F28;
        /* matching device: preserve the old 64-bit counter before increment */
        __asm__("daddu %0,%1,$0" : "=&r"(temp_t5) : "r"(id));
        D_006A2F28 = id + 1;
        M2C_FIELD(arg0, s64 *, 0xB8) = temp_t5;
        if (temp_t4 >= 0) {
            M2C_FIELD(arg0, s32 *, 0xB0) = (s32) (((f32) temp_t4 + 0.499999f) * D_00635484 * 0.016666666f);
            M2C_FIELD(temp_s1, s32 *, 0x48C) = (s32) (M2C_FIELD(temp_s1, s32 *, 0x48C) & ~0x2000);
        }
    }
    temp_f20 = func_00344DC4(temp_s1);
    func_0031BD94(sp, M2C_FIELD(arg0, f32 *, 0x34), M2C_FIELD(arg0, f32 *, 0x38));
    temp_v0 = func_00333A2C(temp_s1, 0, sp, M2C_FIELD(arg0, s64 *, 0xB8), M2C_FIELD(arg0, f32 *, 0x44), M2C_FIELD(arg0, f32 *, 0x40));
    M2C_FIELD(temp_v0, u8 *, 0x38) = (u8) (M2C_FIELD(temp_v0, u8 *, 0x38) | 1);
    func_0031C314(D_00697CF8, temp_v0);
    temp_f0 = M2C_FIELD(arg0, f32 *, 0x40);
    M2C_FIELD(M2C_FIELD(D_006971D8, void **, 0xC0), f32 *, 0x10) = temp_f0;
    M2C_FIELD(M2C_FIELD(D_006971D8, void **, 0xC4), f32 *, 0x10) = temp_f0;
    func_0035383C(arg0 + 0x50, temp_f20);
    return 0;
}
