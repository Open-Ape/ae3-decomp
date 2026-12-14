#include "common.h"
#include "m2c_macros.h"

void func_00104470(void *, s32);
void func_001043E8(void *, s32, s32);
f32 func_001044B8(void *, s32);
int func_001057F4(void);
void func_00108990(void *, f32);
f32 func_0010B0D4(s32, s32);
void func_0010B1F0(s32);
void func_0010B2AC(void *, s32);
void func_0010CD14(void **);
void func_0010EFE0(u8 *, const char *);
void func_0010F7A8(s32, s32, f32);
f32 func_002773D4(s32, s32, s32);

extern char D_006BB688[], D_006BB690[], D_006BB7A0[], D_006BC5E0[];
extern char D_006BC4F0[], D_006BC508[], D_006BC520[], D_006BC538[], D_006BC550[], D_006BC568[];
extern u8 D_0072C6E4;
#define VOICED (*(&D_0072C6E4 + 1))

void func_0045DFD0(void *arg0) {
    f32 temp_f0;
    f32 temp_f20;
    f32 temp_f21;
    f32 temp_f2;
    s32 var_t6;
    s32 var_t6_2;
    void *temp_t6;
    void *temp_t7;

    temp_f21 = func_0010B0D4(0, 2) * 0.03333333f;
    temp_f2 = func_0010B0D4(0, 3) * 0.03333333f;
    var_t6 = -1;
    if ((M2C_FIELD(arg0, u8 *, 0x78) == 0) && !(M2C_FIELD(arg0, f32 *, 0x6C) > 0.0f)) {
        var_t6 = M2C_FIELD(arg0, s32 *, 0x60);
    }
    switch (var_t6) {
    case 0:
        if ((M2C_FIELD(arg0, s32 *, 0x58) - 1) != M2C_FIELD(arg0, s32 *, 0x5C)) {
            M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 0x134), void **, 0x124), f32 *, 0x24) = temp_f21;
            func_0010EFE0(M2C_FIELD(arg0, u8 **, 0xE0), D_006BB690);
            func_0010EFE0(M2C_FIELD(arg0, u8 **, 0x124), D_006BB688);
            func_0010F7A8(M2C_FIELD(arg0, s32 *, 0x124), 0, func_002773D4(M2C_FIELD(arg0, s32 *, 0x124), 0, 0));
        }
        temp_f20 = func_0010B0D4(0, 2) * 0.03333333f;
        temp_f0 = func_0010B0D4(0, 3);
        temp_t7 = M2C_FIELD(arg0, void **, 0x134);
        M2C_FIELD(temp_t7, f32 *, 0x150) = temp_f20;
        M2C_FIELD(temp_t7, f32 *, 0x154) = (f32) ((temp_f0 - 1.0f) * 0.03333333f);
        func_00104470(arg0, 1);
        VOICED = 0;
        func_00108990(D_006BC5E0, 2.0f);
        func_0010B1F0(1);
        return;
    case 1:
        if (func_001044B8(arg0, 1) >= 3.0f) {
            if (VOICED == 0) {
                s32 var_t6_3 = 1;
                if (M2C_FIELD(M2C_FIELD(arg0, void **, 0x12C), f32 *, 0x130) == 0.0f) {
                    var_t6_3 = 0;
                }
                if (!(var_t6_3 & 0xFF)) {
                    char *names[6] = { D_006BC4F0, D_006BC508, D_006BC520, D_006BC538, D_006BC550, D_006BC568 };
                    void *voice = (u8 *) M2C_FIELD(arg0, void **, 0x160) + 0x12C;
                    func_0010B2AC(voice, (s32) (func_001057F4() ? names[2] : names[3]));
                    VOICED = 1;
                }
            }
        }
        if ((M2C_FIELD(arg0, s32 *, 0x58) - 1) != M2C_FIELD(arg0, s32 *, 0x5C)) {
            func_0010F7A8(M2C_FIELD(arg0, s32 *, 0xE0), 0, func_002773D4(M2C_FIELD(arg0, s32 *, 0xE0), 0, 0));
        }
        var_t6_2 = 1;
        if (!(M2C_FIELD(M2C_FIELD(arg0, void **, 0x12C), f32 *, 0x130) >= 50.0f)) {
            var_t6_2 = 0;
        }
        if (var_t6_2 & 0xFF) {
            temp_t6 = M2C_FIELD(arg0, void **, 0x134);
            M2C_FIELD(temp_t6, f32 *, 0x150) = 3.4028235e38f;
            M2C_FIELD(temp_t6, f32 *, 0x154) = 3.4028235e38f;
            func_00104470(arg0, 1);
            func_0010CD14((void **) ((u8 *) arg0 + 0x2070));
            return;
        }
        break;
    case 2:
        if (temp_f2 <= M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 0x134), void **, 0x124), f32 *, 0x24)) {
            func_001043E8(arg0, 5, 1);
            func_00108990(D_006BB7A0, 2.0f);
            func_0010B1F0(0);
            return;
        }
        return;
    }
}
