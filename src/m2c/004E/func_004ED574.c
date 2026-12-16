#include "common.h"
#include "m2c_macros.h"

s32 func_002885D8();
s32 func_00288684();
void *func_002886C0(s32);
void func_002889A8(void *, f32, f32, f32, f32);
void func_00288AB0();
void func_00288BD4();
extern M2C_UNK D_006E6018;

void func_004ED574(void *arg0) {
    void *temp_t6;
    void *temp_t6_2;
    void *temp_t7;
    void *temp_t7_2;
    void *temp_t7_3;
    void *temp_t7_4;
    void *temp_v0;
    void *temp_v0_2;
    void *var_s0;

    var_s0 = arg0;
    func_002885D8(0x11, &D_006E6018);
    M2C_FIELD(var_s0, s32 *, 8) = func_00288684(0x11, &D_006E6018);
    temp_v0 = func_002886C0(0x11);
    M2C_FIELD(var_s0, void **, 0) = temp_v0;
    func_00288AB0(temp_v0, M2C_FIELD(var_s0, s32 *, 8), -1, -1);
    temp_t6 = M2C_FIELD(var_s0, void **, 0);
    M2C_FIELD(temp_t6, s32 *, 4) = (s32) (M2C_FIELD(temp_t6, s32 *, 4) & ~0xE);
    func_00288BD4(temp_t6, 1, 1);
    M2C_FIELD(M2C_FIELD(var_s0, void **, 0), s8 *, 0x85) = 6;
    M2C_FIELD(M2C_FIELD(var_s0, void **, 0), s8 *, 0x84) = 0;
    temp_t7 = M2C_FIELD(var_s0, void **, 0);
    M2C_FIELD(temp_t7, s32 *, 0x74) = 0x80000000;
    M2C_FIELD(temp_t7, s32 *, 0x78) = 0x80000000;
    M2C_FIELD(temp_t7, s32 *, 0x7C) = 0x80000000;
    M2C_FIELD(temp_t7, s32 *, 0x80) = 0x80000000;
    M2C_FIELD(temp_t7, f32 *, 0x44) = 0.5f;
    M2C_FIELD(temp_t7, f32 *, 0x48) = 0.5f;
    M2C_FIELD(temp_t7, f32 *, 0x58) = 0.5f;
    M2C_FIELD(temp_t7, f32 *, 0x5C) = 0.5f;
    func_002889A8(temp_t7, 0.0f, 0.0f, 1.0f, 1.0f);
    temp_t7_2 = M2C_FIELD(var_s0, void **, 0);
    M2C_FIELD(temp_t7_2, f32 *, 0x64) = 0.0f;
    M2C_FIELD(temp_t7_2, f32 *, 0x68) = 0.0f;
    M2C_FIELD(temp_t7_2, f32 *, 0x6C) = 1.0f;
    M2C_FIELD(temp_t7_2, f32 *, 0x70) = 1.0f;
    func_002885D8(0x11, &D_006E6018);
    M2C_FIELD(var_s0, s32 *, 8) = func_00288684(0x11, &D_006E6018);
    temp_v0_2 = func_002886C0(0x11);
    M2C_FIELD(var_s0, void **, 4) = temp_v0_2;
    func_00288AB0(temp_v0_2, M2C_FIELD(var_s0, s32 *, 8), -1, -1);
    temp_t6_2 = M2C_FIELD(var_s0, void **, 4);
    M2C_FIELD(temp_t6_2, s32 *, 4) = (s32) (M2C_FIELD(temp_t6_2, s32 *, 4) & ~0xE);
    func_00288BD4(temp_t6_2, 1, 1);
    M2C_FIELD(M2C_FIELD(var_s0, void **, 4), s8 *, 0x85) = 5;
    M2C_FIELD(M2C_FIELD(var_s0, void **, 4), s8 *, 0x84) = 0;
    temp_t7_3 = M2C_FIELD(var_s0, void **, 4);
    M2C_FIELD(temp_t7_3, f32 *, 0x44) = 0.5f;
    M2C_FIELD(temp_t7_3, f32 *, 0x48) = 0.5f;
    M2C_FIELD(temp_t7_3, f32 *, 0x58) = 0.5f;
    M2C_FIELD(temp_t7_3, f32 *, 0x5C) = 0.5f;
    func_002889A8(temp_t7_3, 0.0f, 0.0f, 1.0f, 1.0f);
    temp_t7_4 = M2C_FIELD(var_s0, void **, 4);
    M2C_FIELD(temp_t7_4, f32 *, 0x64) = 0.0f;
    M2C_FIELD(temp_t7_4, f32 *, 0x68) = 0.0f;
    M2C_FIELD(temp_t7_4, f32 *, 0x6C) = 1.0f;
    M2C_FIELD(temp_t7_4, f32 *, 0x70) = 1.0f;
    M2C_FIELD(var_s0, f32 *, 0x10) = 0.0f;
    M2C_FIELD(var_s0, f32 *, 0xC) = 0.0f;
    M2C_FIELD(var_s0, f32 *, 0x18) = 0.0f;
    M2C_FIELD(var_s0, f32 *, 0x14) = 0.0f;
}
