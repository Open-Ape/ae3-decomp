/* matching device: -Os -G0 -fno-cse-skip-blocks preserves instruction order and register allocation. */
#include "common.h"
#include "m2c_macros.h"
void func_0038DBF8(s32, f32, u8);
M2C_UNK func_0038DEB0(s32, s32, M2C_UNK, f32, f32, f32);
void func_0038EC34(s32, s32, f32, f32);
void func_0038F998(s32, s32, f32, f32);
extern void *D_00692708;

/* matching device: compute the floating maximum with max.s. */
static inline f32 EE_fmaxx(f32 a, f32 b) { f32 r; __asm__("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b)); return r; }
void func_0053E6D0(void *arg0, f32 alpha) {
    f32 temp_f12;
    f32 temp_f12_2;
    f32 temp_f12_3;
    f32 temp_f12_4;
    f32 temp_f12_5;
    f32 temp_f12_6;
    f32 temp_f1;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f23;
    f32 var_f0;
    s32 temp_t6;

    func_0038DBF8(M2C_FIELD(arg0, s32 *, 0), alpha, 0);
    temp_t6 = M2C_FIELD(D_00692708, s32 *, 0x58);
    temp_f23 = 1.0f - M2C_FIELD(D_00692708, f32 *, 0x5C);
    if ((temp_t6 == 0x5A) || (temp_t6 == 0x78)) {
        M2C_FIELD(arg0, f32 *, 0x2C) = 2.0f;
    }
    temp_f1 = M2C_FIELD(arg0, f32 *, 0x2C);
    var_f0 = 1.0f;
    if (!(temp_f1 <= 1.0f)) {
        var_f0 = temp_f1 - 0.16f;
    }
    M2C_FIELD(arg0, f32 *, 0x2C) = var_f0;
    temp_f20 = EE_fmaxx((f32) (((/* matching device: preserve field access. */ M2C_FIELD(arg0, volatile f32 *, 0x2C) - 1.0f) * 0.2f) + 1.0f), 1.0f);
    func_0038F998(M2C_FIELD(arg0, s32 *, 0), M2C_FIELD(arg0, s32 *, 0x14), temp_f20, temp_f20);
    func_0038F998(M2C_FIELD(arg0, s32 *, 0), M2C_FIELD(arg0, s32 *, 0x18), temp_f20, temp_f20);
    func_0038F998(M2C_FIELD(arg0, s32 *, 0), M2C_FIELD(arg0, s32 *, 0x20), temp_f20, temp_f20);
    func_0038F998(M2C_FIELD(arg0, s32 *, 0), M2C_FIELD(arg0, s32 *, 0x24), temp_f20, temp_f20);
    temp_f12 = M2C_FIELD(arg0, f32 *, 0x2C);
    func_0038DEB0(M2C_FIELD(arg0, s32 *, 0), M2C_FIELD(arg0, s32 *, 0x10), 1, temp_f12, temp_f12, temp_f12);
    temp_f12_2 = M2C_FIELD(arg0, f32 *, 0x2C);
    func_0038DEB0(M2C_FIELD(arg0, s32 *, 0), M2C_FIELD(arg0, s32 *, 0x14), 1, temp_f12_2, temp_f12_2, temp_f12_2);
    temp_f12_3 = M2C_FIELD(arg0, f32 *, 0x2C);
    func_0038DEB0(M2C_FIELD(arg0, s32 *, 0), M2C_FIELD(arg0, s32 *, 0x18), 1, temp_f12_3, temp_f12_3, temp_f12_3);
    temp_f12_4 = M2C_FIELD(arg0, f32 *, 0x2C);
    func_0038DEB0(M2C_FIELD(arg0, s32 *, 0), M2C_FIELD(arg0, s32 *, 0x1C), 1, temp_f12_4, temp_f12_4, temp_f12_4);
    temp_f12_5 = M2C_FIELD(arg0, f32 *, 0x2C);
    func_0038DEB0(M2C_FIELD(arg0, s32 *, 0), M2C_FIELD(arg0, s32 *, 0x20), 1, temp_f12_5, temp_f12_5, temp_f12_5);
    temp_f12_6 = M2C_FIELD(arg0, f32 *, 0x2C);
    func_0038DEB0(M2C_FIELD(arg0, s32 *, 0), M2C_FIELD(arg0, s32 *, 0x24), 1, temp_f12_6, temp_f12_6, temp_f12_6);
    temp_f20_2 = temp_f23 * -0.42f;
    func_0038EC34(M2C_FIELD(arg0, s32 *, 0), M2C_FIELD(arg0, s32 *, 0x10), temp_f20_2, (1.0f - M2C_FIELD(arg0, f32 *, 0x28)) * 0.06f);
    func_0038EC34(M2C_FIELD(arg0, s32 *, 0), M2C_FIELD(arg0, s32 *, 0x14), temp_f20_2, (1.0f - M2C_FIELD(arg0, f32 *, 0x28)) * 0.06f);
    func_0038EC34(M2C_FIELD(arg0, s32 *, 0), M2C_FIELD(arg0, s32 *, 0x18), temp_f20_2, (1.0f - M2C_FIELD(arg0, f32 *, 0x28)) * 0.06f);
    func_0038EC34(M2C_FIELD(arg0, s32 *, 0), M2C_FIELD(arg0, s32 *, 0x1C), temp_f20_2, (1.0f - M2C_FIELD(arg0, f32 *, 0x28)) * 0.06f);
    func_0038EC34(M2C_FIELD(arg0, s32 *, 0), M2C_FIELD(arg0, s32 *, 0x20), temp_f20_2, (1.0f - M2C_FIELD(arg0, f32 *, 0x28)) * 0.06f);
    func_0038EC34(M2C_FIELD(arg0, s32 *, 0), M2C_FIELD(arg0, s32 *, 0x24), temp_f20_2, (1.0f - M2C_FIELD(arg0, f32 *, 0x28)) * 0.06f);
}
