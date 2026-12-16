#include "common.h"
#include "m2c_macros.h"
void func_00202DE8(f32, f32);
M2C_UNK func_0020BC3C(s32, s32, f32);
s32 func_00221644(void);
s32 func_00252B3C(void **, void *, s32, s32);
s32 func_00252B8C(void **, void *);
s32 func_00252C18(void **);
void **func_00252E1C(void);
void func_0026CCC0();
void func_0026DD4C();
void func_0026DDC8();
void func_0026DF68();
void ***func_00281870(void);
s32 func_00281994();
void func_00288530();
void func_002ABCA0(s32, f32, f32);
void func_002B8354(s32, f32, f32);
void **func_0032161C();
s32 func_003216BC();
typedef struct { s128 v[4]; } Matrix;
Matrix *func_00359F44(void *, void *);
void func_00441F40();
typedef float v4sf __attribute__((vector_size(16)));
v4sf *func_00441F70();
extern s32 D_006A3318;
extern s32 D_006A331C;
extern M2C_UNK D_006EFDC0;
extern s128 D_006EFE50;
extern s128 D_006EFE60;
extern M2C_UNK D_006EFE70;

void func_00527EA8(void *arg0) {
    u8 sp[0x110] __attribute__((aligned(16)));
    void **temp_v0;
    void **var_s0;
    void *var_s1;
    void *var_s2;
    void *var_s4;
    void *var_s5;
    void **temp_v0_2;
    void **temp_v0_3;
    void **temp_v0_5;
    Matrix *temp_v0_4;
    void *var_s3;

    var_s1 = (sp + 0x10);
    var_s2 = (sp + 0x50);
    var_s3 = arg0;
    var_s4 = (sp + 0xD0);
    var_s5 = var_s3 + 0x200;
    func_00288530(0x1E);
    func_00288530(0x1D);
    temp_v0 = func_00252E1C();
    var_s0 = temp_v0;
    func_0026DD4C(sp, func_00252B3C(var_s0, &D_006EFDC0, func_00252C18(temp_v0), 0));
    func_0026DF68(sp);
    func_0026DDC8(sp);
    func_00252B8C(var_s0, &D_006EFE70);
    func_0026CCC0();
    func_002ABCA0(D_006A3318, 1.0f, 0.03f);
    func_002B8354(D_006A331C, 1.0f, 0.03f);
    M2C_FIELD(func_00281994(func_00281870()), s64 *, 0x58) = (s64) M2C_FIELD(var_s3, s64 *, 0x10);
    func_00441F40(var_s1);
    temp_v0_2 = (void **)func_00221644();
    M2C_FIELD(*temp_v0_2, M2C_UNK (**)(void **, s128, void *), 0xC)(temp_v0_2, D_006EFE50, var_s1);
    temp_v0_3 = (void **)func_00221644();
    var_s0 = M2C_FIELD(*temp_v0_3, void **(**)(void **, s128), 8)(temp_v0_3, D_006EFE60);
    func_00441F40(var_s4);
    temp_v0_4 = func_00359F44(var_s4, var_s1);
    M2C_FIELD(sp, Matrix *, 0x90) = *temp_v0_4;
    func_00441F40(var_s2);
    func_00441F70(var_s2, var_s5, (sp + 0x90));
    M2C_FIELD(*var_s0, void (**)(void **, void *, int), 0)(var_s0, var_s2, 0);
    if (func_0032161C() != NULL) {
        temp_v0_5 = func_0032161C();
        M2C_FIELD(*temp_v0_5, void (**)(void **, M2C_UNK), 0x14)(temp_v0_5, 1);
    }
    func_0020BC3C(func_003216BC(), 0, 0.0f);
    func_00202DE8(1.0f, 0.33f);
}
