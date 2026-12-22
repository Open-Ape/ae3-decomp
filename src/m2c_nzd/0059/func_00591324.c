#include "common.h"
#include "m2c_macros.h"

void func_002465D0(void *);
void func_003482C0(void *, s32, s32, M2C_UNK *, f32);
f32 func_0036F548(M2C_UNK *, f32, f32);
extern M2C_UNK D_00698E48;
extern M2C_UNK D_0070BDE0;
#ifdef VERSION_SCPS_15096
void func_002464B0(void *, M2C_UNK *, f32, f32);
extern M2C_UNK D_JP_0071E920;
#endif

void func_00591324(void *arg0) {
    s32 temp_hi;
    s32 temp_t7;
    s32 var_s0;
    void *temp_s2;
    void *temp_t6;

    temp_s2 = M2C_FIELD(arg0, void **, 0x20);
    temp_hi = (s32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x38), s32 *, 0xA4) % 40;
    if (temp_hi != 0) {
        var_s0 = ((temp_hi ^ 0x14) != 0) ? 0 : 7;
    } else {
        var_s0 = 8;
    }
    if (var_s0 != 0) {
        func_003482C0(temp_s2 + 0x3D0, 0, var_s0, &D_0070BDE0, func_0036F548(&D_00698E48, 0.4f, 0.7f));
#ifdef VERSION_SCPS_15096
        func_002464B0(M2C_FIELD(M2C_FIELD(M2C_FIELD(temp_s2, void **, 0x2E4), void **, 4), void **, 8), &D_JP_0071E920, 1.0f, 1.0f);
        M2C_FIELD(M2C_FIELD(M2C_FIELD(M2C_FIELD(temp_s2, void **, 0x2E4), void **, 4), void **, 8), void **, 0x24) = NULL;
#endif
    }
    temp_t6 = M2C_FIELD(arg0, void **, 0x38);
    temp_t7 = M2C_FIELD(temp_t6, s32 *, 0xA4) - 1;
    M2C_FIELD(temp_t6, s32 *, 0xA4) = temp_t7;
    if (temp_t7 == 0) {
        func_002465D0(M2C_FIELD(M2C_FIELD(M2C_FIELD(temp_s2, void **, 0x2E4), void **, 4), void **, 8));
    }
}
