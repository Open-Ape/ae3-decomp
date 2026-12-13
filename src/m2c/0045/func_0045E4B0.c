#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001043E8(void *, M2C_UNK, M2C_UNK);
M2C_UNK func_00104470(void *, M2C_UNK);
M2C_UNK func_00108990(M2C_UNK *, f32);
f32 func_0010B0D4(M2C_UNK, M2C_UNK);
M2C_UNK func_0010B1F0(M2C_UNK);
M2C_UNK func_0010CD14(void *);
M2C_UNK func_0010EFE0(s32, M2C_UNK *);
M2C_UNK func_0010F7A8(s32, M2C_UNK, f32);
f32 func_002773D4(s32, M2C_UNK, M2C_UNK);
extern M2C_UNK D_006BB688;
extern M2C_UNK D_006BB6D0;
extern M2C_UNK D_006BB7A0;
extern M2C_UNK D_006BC618;

void func_0045E4B0(void *arg0) {
    f32 temp_f0;
    f32 temp_f20;
    f32 temp_f21;
    f32 temp_f2;
    s32 var_t6;
    s32 var_t6_2;
    void *temp_t6;
    void *temp_t7;

    temp_f21 = func_0010B0D4(0, 4) * 0.03333333f;
    temp_f2 = func_0010B0D4(0, 5) * 0.03333333f;
    var_t6 = -1;
    if ((M2C_FIELD(arg0, u8 *, 0x78) == 0) && !(M2C_FIELD(arg0, f32 *, 0x6C) > 0.0f)) {
        var_t6 = M2C_FIELD(arg0, s32 *, 0x60);
    }
    switch (var_t6) {                               /* irregular */
    case 0:
        if ((M2C_FIELD(arg0, s32 *, 0x58) - 1) != M2C_FIELD(arg0, s32 *, 0x5C)) {
            M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 0x134), void **, 0x124), f32 *, 0x24) = temp_f21;
            func_0010EFE0(M2C_FIELD(arg0, s32 *, 0xE0), &D_006BB6D0);
            func_0010EFE0(M2C_FIELD(arg0, s32 *, 0x124), &D_006BB688);
            func_0010F7A8(M2C_FIELD(arg0, s32 *, 0x124), 0, func_002773D4(M2C_FIELD(arg0, s32 *, 0x124), 0, 0));
        }
        temp_f20 = func_0010B0D4(0, 4) * 0.03333333f;
        temp_f0 = func_0010B0D4(0, 5);
        temp_t7 = M2C_FIELD(arg0, void **, 0x134);
        M2C_FIELD(temp_t7, f32 *, 0x150) = temp_f20;
        M2C_FIELD(temp_t7, f32 *, 0x154) = (f32) ((temp_f0 - 1.0f) * 0.03333333f);
        func_00104470(arg0, 1);
        func_00108990(&D_006BC618, 2.0f);
        func_0010B1F0(1);
        return;
    case 2:
        if (temp_f2 <= M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 0x134), void **, 0x124), f32 *, 0x24)) {
            func_001043E8(arg0, 7, 1);
            func_0010CD14(arg0 + 0x870);
            func_0010CD14(arg0 + 0x950);
            func_00108990(&D_006BB7A0, 2.0f);
            return;
        }
        return;
    case 1:
        if ((M2C_FIELD(arg0, s32 *, 0x58) - 1) != M2C_FIELD(arg0, s32 *, 0x5C)) {
            func_0010F7A8(M2C_FIELD(arg0, s32 *, 0xE0), 0, func_002773D4(M2C_FIELD(arg0, s32 *, 0xE0), 0, 0));
        }
        var_t6_2 = 1;
        if (!(M2C_FIELD(M2C_FIELD(arg0, void **, 0x128), f32 *, 0x130) >= 50.0f)) {
            var_t6_2 = 0;
        }
        if (var_t6_2 & 0xFF) {
            temp_t6 = M2C_FIELD(arg0, void **, 0x134);
            M2C_FIELD(temp_t6, f32 *, 0x150) = 3.4028235e38f;
            M2C_FIELD(temp_t6, f32 *, 0x154) = 3.4028235e38f;
            func_00104470(arg0, 1);
            func_0010CD14(arg0 + 0x1FF0);
            return;
        }
        break;
    }
}
