#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0018B5E8(void *, M2C_UNK);
M2C_UNK func_0018BFA4(void *, s32);
s32 func_00275FF8(s32);
M2C_UNK func_00276F68(void *, void *, M2C_UNK, M2C_UNK);
f32 fmodf(f32, f32);                                /* extern */
s128 func_0019EDF4(void *);                         /* extern */
extern f32 D_00635488;
extern M2C_UNK D_00733950;

s32 func_001A0CAC(void *arg0, void *arg1) {
    void *temp_s0;
    void *temp_s0_2;

    temp_s0 = M2C_FIELD(arg0, void **, 4);
    M2C_FIELD(temp_s0, f32 *, 0x704) = fmodf(M2C_FIELD(arg0, f32 *, 8) * 25.132742f, 6.2831855f);
    temp_s0_2 = M2C_FIELD(arg0, void **, 4);
    M2C_FIELD(arg0, f32 *, 8) = (f32) (M2C_FIELD(arg0, f32 *, 8) + D_00635488);
    M2C_FIELD(temp_s0_2, s128 *, 0x6D0) = func_0019EDF4(temp_s0_2 + 0x10);
    M2C_FIELD(arg0, f32 *, 0xC) = (f32) (M2C_FIELD(arg0, f32 *, 0xC) + D_00635488);
    if (M2C_FIELD(arg0, f32 *, 8) >= 2.0f) {
        func_00276F68(M2C_FIELD(M2C_FIELD(arg0, void **, 4), void **, 0x30), &D_00733950, 0, 0);
        func_0018B5E8(M2C_FIELD(arg0, void **, 4) + 0x474, 2);
        func_0018B5E8(arg1, 2);
    } else {
        func_0018BFA4(M2C_FIELD(arg0, void **, 4) + 0x2FF0, func_00275FF8((s32) M2C_FIELD(M2C_FIELD(arg0, void **, 4), void **, 0x30)));
    }
    return 0;
}
