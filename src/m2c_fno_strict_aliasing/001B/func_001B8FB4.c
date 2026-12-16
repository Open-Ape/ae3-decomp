/* matching device: -Os -G0 -fno-strict-aliasing preserves instruction ordering and register allocation. */
#include "common.h"
#include "m2c_macros.h"
int func_0018B5E8(void *, int);
extern M2C_UNK D_006ACE08;
extern s8 D_00735B18;
extern M2C_UNK *D_00735B20;

s32 func_001B8FB4(void *arg0) {
    void *temp_t7;

    if (D_00735B18 == 0) {
        D_00735B18 = 1;
        D_00735B20 = &D_006ACE08;
    }
    temp_t7 = M2C_FIELD(arg0, void **, 0x10);
    M2C_FIELD(temp_t7, s8 *, 0xA2) = 0;
    M2C_FIELD(temp_t7, s32 *, 0xA4) = 0;
    M2C_FIELD(arg0, f32 *, 0x3B0) = 0.2f;
    M2C_FIELD(arg0, f32 *, 0x3AC) = 0.2f;
    M2C_FIELD(arg0, M2C_UNK ***, 0x3C0) = &D_00735B20;
    M2C_FIELD(arg0, s32 *, 0x3B4) = 5;
    func_0018B5E8(arg0 + 0x3C4, 3);
    return 0;
}
