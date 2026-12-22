#include "common.h"
#include "m2c_macros.h"

u8 func_001DB31C();
void func_0035E75C();
void func_0049A688();
extern s8 D_0072C7A0;
extern s8 D_00771798;

void func_0024CA3C(void *arg0, s32 arg1, s32 arg2) {
    u8 sp[0x10] __attribute__((aligned(16)));
    s32 temp_t7;
    s32 var_s2;
    /* matching device: retain both address assignments for the guard and service loads. */
    s8 *var_s1;
    void *var_s0;

    var_s1 = &D_0072C7A0;
    var_s0 = arg0;
    M2C_FIELD(sp, s32 *, 0x8) = arg1;
    var_s2 = arg2;
    if (D_0072C7A0 == 0) {
        func_0049A688(&D_00771798);
        D_0072C7A0 = 1;
    }
    var_s1 = &D_00771798;
    if (M2C_FIELD(sp, s32 *, 0x8) == 0) {
        func_0035E75C(sp, (sp + 0x4), (sp + 0x8), (sp + 0xC));
    }
    func_001DB31C(&D_00771798, var_s0 + 0x10, M2C_FIELD(var_s0, s32 *, 0x14), M2C_FIELD(sp, s32 *, 0x8), var_s2, 1);
#ifdef VERSION_SCPS_15096
    if (M2C_FIELD(var_s0, s32 *, 0x64) < M2C_FIELD(M2C_FIELD(var_s0, void **, 0x18), s32 *, 0x10)) {
        temp_t7 = M2C_FIELD(var_s0, s32 *, 0x44) + 1;
        M2C_FIELD(var_s0, s32 *, 0x44) = temp_t7;
        if (temp_t7 >= M2C_FIELD(var_s0, s32 *, 0x68)) {
            M2C_FIELD(var_s0, s32 *, 0x44) = 0;
        }
        s32 index = M2C_FIELD(var_s0, s32 *, 0x44) * 4;
        func_001DB31C(&D_00771798, var_s0 + 0xC, M2C_FIELD(var_s0, s32 *, 0x14), M2C_FIELD(((u8 *)var_s0 + index), s32 *, 0x28), M2C_FIELD(var_s0, s32 *, 0x4C), 0);
        M2C_FIELD(var_s0, s8 *, 0x6D) = 1;
    }
#else
    if (M2C_FIELD(var_s0, s32 *, 0x74) < M2C_FIELD(M2C_FIELD(var_s0, void **, 0x1C), s32 *, 0x10)) {
        temp_t7 = M2C_FIELD(var_s0, s32 *, 0x50) + 1;
        M2C_FIELD(var_s0, s32 *, 0x50) = temp_t7;
        if (temp_t7 >= M2C_FIELD(var_s0, s32 *, 0x78)) {
            M2C_FIELD(var_s0, s32 *, 0x50) = 0;
        }
        s32 index = M2C_FIELD(var_s0, s32 *, 0x50) * 4;
        func_001DB31C(&D_00771798, var_s0 + 0xC, M2C_FIELD(var_s0, s32 *, 0x14), M2C_FIELD(((u8 *)var_s0 + index), s32 *, 0x34), M2C_FIELD(var_s0, s32 *, 0x58), 0);
        M2C_FIELD(var_s0, s8 *, 0x7D) = 1;
    }
#endif
}
