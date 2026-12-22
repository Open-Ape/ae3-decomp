#include "common.h"
#include "m2c_macros.h"
void func_001F0268();
void func_00295870();
void func_00295A58();
void func_002A8930();
void * func_002A8FFC();
s32 func_00362178();
s32 func_003704E8();
s32 func_0037052C();
extern M2C_UNK D_006F0A70;
extern M2C_UNK D_006F0A88;
extern M2C_UNK D_006F0B30;
extern M2C_UNK D_006F0BB8;

void func_00295658(void *arg0, s32 arg1, s32 arg2) {
    s32 var_s2;
    u8 var_s3;
    void *temp_v0;
    void *temp_v0_2;
    void *temp_v0_3;
    void *temp_v0_4;
    void *temp_v0_5;
    void *temp_v0_6;
    void *temp_v0_7;
    void *var_s0;
    void *var_s1;

    var_s0 = arg0;
    var_s2 = arg2 & 0xFF;
    var_s3 = arg1 & 0xFF;
    var_s1 = M2C_FIELD(M2C_FIELD(arg0, void **, 8), void **, 0x114);
    if (var_s3 != 0) {
        if (func_0037052C(M2C_FIELD(arg0, s32 *, 0x140)) & 0xFF) {
            func_001F0268(func_003704E8(M2C_FIELD(var_s0, s32 *, 0x140)));
        }
        if (func_0037052C(M2C_FIELD(var_s0, s32 *, 0x144)) & 0xFF) {
            func_001F0268(func_003704E8(M2C_FIELD(var_s0, s32 *, 0x144)));
        }
        temp_v0 = func_002A8FFC(var_s1, &D_006F0B30);
        if (temp_v0 != NULL) {
            M2C_FIELD(temp_v0, f32 *, 0x30) = (f32) (M2C_FIELD(*M2C_FIELD(temp_v0, void ***, 0x88), f32 *, 8) - 1.0f);
        }
        temp_v0_2 = func_002A8FFC(var_s1, &D_006F0BB8);
        if (temp_v0_2 != NULL) {
            M2C_FIELD(temp_v0_2, s32 *, 0x30) = 0;
        }
        temp_v0_3 = func_002A8FFC(var_s1, &D_006F0A88);
        if (temp_v0_3 != NULL) {
            func_002A8930(temp_v0_3, 0);
        }
        M2C_FIELD(var_s0, f32 *, 0x170) = 1.0f;
        func_00362178(var_s0 + 0x80);
        temp_v0_4 = func_002A8FFC(M2C_FIELD(M2C_FIELD(var_s0, void **, 8), void **, 0x114), &D_006F0A70);
        if (temp_v0_4 != NULL) {
            M2C_FIELD(temp_v0_4, f32 *, 0x2C) = 1.0f;
            M2C_FIELD(temp_v0_4, s32 *, 0x30) = 0;
        }
    } else {
        temp_v0_5 = func_002A8FFC(var_s1, &D_006F0B30);
        if (temp_v0_5 != NULL) {
            M2C_FIELD(temp_v0_5, s32 *, 0x30) = 0;
        }
        temp_v0_6 = func_002A8FFC(var_s1, &D_006F0BB8);
        if (temp_v0_6 != NULL) {
            M2C_FIELD(temp_v0_6, f32 *, 0x30) = (f32) (M2C_FIELD(*M2C_FIELD(temp_v0_6, void ***, 0x88), f32 *, 8) - 1.0f);
        }
        if (var_s2 != 0) {
            func_00295870(var_s0);
        }
        if (M2C_FIELD(var_s0, s32 *, 0x164) >= 2) {
#ifdef VERSION_SCPS_15096
            void *item = func_002A8FFC(var_s1, &D_006F0A88);
            if (item != NULL) {
                func_002A8930(item, 1);
            }
#else
            func_00295A58(var_s0);
#endif
        }
        M2C_FIELD(var_s0, f32 *, 0x170) = 0.4f;
        func_00362178(var_s0 + 0xA0);
        temp_v0_7 = func_002A8FFC(M2C_FIELD(M2C_FIELD(var_s0, void **, 8), void **, 0x114), &D_006F0A70);
        if (temp_v0_7 != NULL) {
            M2C_FIELD(temp_v0_7, f32 *, 0x30) = (f32) (M2C_FIELD(*M2C_FIELD(temp_v0_7, void ***, 0x88), f32 *, 8) - 1.0f);
            M2C_FIELD(temp_v0_7, f32 *, 0x2C) = 1.0f;
        }
    }
    M2C_FIELD(var_s0, s8 *, 0x155) = var_s3;
}
