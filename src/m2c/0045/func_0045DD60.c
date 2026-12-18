#include "common.h"
#include "m2c_macros.h"

void func_001043E8(void *, s32, u8);
void func_00104470(void *, s32);
f32 func_0010B0D4(s32, s32);
void func_0010B1F0(s32);
void func_0010CD64(void *, f32);
void func_0010EFE0(void *, const char *);
f32 func_0010F7A8(void *, s32, f32);
f32 func_002773D4(void *, s32, s32);
extern M2C_UNK D_006BB688;
extern M2C_UNK D_006BB690;

void func_0045DD60(void *arg0) {
    f32 temp_f0;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f21;
    s32 var_t4;
    s32 var_t6;
    _Bool *temp_t6_2;
    void *temp_a7;
    void *temp_t6;
    void *temp_t7;
    void *var_t5;

    temp_f21 = func_0010B0D4(0, 1) * 0.03333333f;
    temp_f20 = func_0010B0D4(0, 2) * 0.03333333f;
    var_t6 = -1;
    if ((M2C_FIELD(arg0, u8 *, 0x78) == 0) && !(M2C_FIELD(arg0, f32 *, 0x6C) > 0.0f)) {
        var_t6 = M2C_FIELD(arg0, s32 *, 0x60);
    }
    /* matching device: retain both empty arms of the signed dispatch. */
    if (var_t6 != 1) {
        if (var_t6 >= 2) {

        } else if (var_t6 != 0) {

        } else {
            if ((M2C_FIELD(arg0, s32 *, 0x58) - 1) != M2C_FIELD(arg0, s32 *, 0x5C)) {
                M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 0x134), void **, 0x124), f32 *, 0x24) = temp_f21;
                func_0010EFE0(M2C_FIELD(arg0, void **, 0xE0), (const char *)&D_006BB690);
                temp_t6 = M2C_FIELD(arg0, void **, 0x134);
                temp_a7 = arg0 + 0x2E30;
                var_t4 = 0;
                var_t5 = temp_a7;
                M2C_FIELD(temp_t6, f32 *, 0x150) = 3.4028235e38f;
                M2C_FIELD(temp_t6, f32 *, 0x154) = 3.4028235e38f;
                do {
                    M2C_FIELD(var_t5, s32 *, 4) = 0;
                    temp_t6_2 = temp_a7 + var_t4;
                    var_t4 += 1;
                    M2C_FIELD(var_t5, f32 *, 0x10) = 0.5f;
                    *temp_t6_2 = 1;
                    var_t5 += 4;
                } while (var_t4 < 3);
                func_0010EFE0(M2C_FIELD(arg0, void **, 0x124), (const char *)&D_006BB688);
                func_0010F7A8(M2C_FIELD(arg0, void **, 0x124), 0, func_002773D4(M2C_FIELD(arg0, void **, 0x124), 0, 0));
            }
            func_0010CD64(arg0 + 0xDF0, 6.5f);
            func_0010CD64(arg0 + 0xF70, 15.0f);
            func_00104470(arg0, 1);
        }
    } else {
        if ((M2C_FIELD(arg0, s32 *, 0x58) - 1) != M2C_FIELD(arg0, s32 *, 0x5C)) {
            func_0010F7A8(M2C_FIELD(arg0, void **, 0xE0), 0, func_002773D4(M2C_FIELD(arg0, void **, 0xE0), 0, 0));
        }
        if ((temp_f20 - 10.0f) <= M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 0x134), void **, 0x124), f32 *, 0x24)) {
            func_0010B1F0(1);
        }
        if (!(temp_f20 <= M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 0x134), void **, 0x124), f32 *, 0x24))) {
            return;
        }
        temp_f20_2 = func_0010B0D4(0, 2) * 0.03333333f;
        temp_f0 = func_0010B0D4(0, 3);
        temp_t7 = M2C_FIELD(arg0, void **, 0x134);
        M2C_FIELD(temp_t7, f32 *, 0x150) = temp_f20_2;
        M2C_FIELD(temp_t7, f32 *, 0x154) = (f32) ((temp_f0 - 1.0f) * 0.03333333f);
        func_001043E8(arg0, 4, 1);
    }
}
