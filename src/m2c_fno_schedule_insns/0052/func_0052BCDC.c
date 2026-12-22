/* matching device: -Os -G0 -fno-schedule-insns for instruction order and register allocation. */
#include "common.h"
#include "m2c_macros.h"
void func_0029AD68(void *, s32);
s32 func_0038872C(s32, s32);
void func_003887E8(M2C_UNK **, s32, s32);
void func_0052C7E4(void *);
extern u8 D_00647930;
extern u8 D_00649910[];
extern M2C_UNK D_006F1598;
extern M2C_UNK D_006F15A0;
extern M2C_UNK D_006F15E0;
extern M2C_UNK D_006F15F0;

#ifdef VERSION_SCPS_15096
extern s32 D_006354CC; /* language */
static inline _Bool isLanguage(s32 language) { return D_006354CC == language; }
#endif

void func_0052BCDC(void *arg0) {
    s32 var_t5;
    /* matching device: pin temp_t4 to its original register. */
    register u8 temp_t4 asm("t4");
    void *temp_s1;
    void *temp_t6;
    void *var_a0;

    func_0029AD68(arg0, 1);
#ifdef VERSION_SCPS_15096
    if (!isLanguage(1)) {
#else
    if (D_00647930 == 0) {
#endif
        M2C_FIELD(M2C_FIELD(arg0, void **, 0), void (**)(void *), 0x10)(arg0);
        M2C_FIELD(arg0, s32 *, 0x1BC) = 0;
        const u8 *table = D_00649910;
        var_t5 = 0;
        do {
            temp_t4 = M2C_FIELD((M2C_FIELD(((var_t5 * 0x18) + M2C_FIELD(arg0, s32 *, 4)), s32 *, 0x14) + (s32)table), u8 *, 0x306);
            temp_t6 = (void *)(var_t5 + (s32)arg0);
            if (temp_t4 != 0) {
                M2C_FIELD(arg0, s32 *, 0x1BC) = (s32) (M2C_FIELD(arg0, s32 *, 0x1BC) + 1);
            }
            var_t5 += 1;
            M2C_FIELD(temp_t6, u8 *, 0x100) = temp_t4;
        } while (var_t5 < 3);
        func_0052C7E4(arg0);
    }
#ifdef VERSION_SCPS_15096
    if (isLanguage(1)) {
#else
    if (D_00647930 != 0) {
#endif
        var_a0 = arg0 + 0x1B4;
        func_003887E8(var_a0, (s32)&D_006F1598, (s32)&D_006F15A0);
        return;
    }
    temp_s1 = arg0 + 0x1B4;
    func_0038872C((s32)temp_s1, (s32)&D_006F15E0);
    if (M2C_FIELD(arg0, s32 *, 0x1BC) == 0) {
        var_a0 = temp_s1;

        func_003887E8(var_a0, (s32)&D_006F1598, (s32)&D_006F15F0);
    }
}
