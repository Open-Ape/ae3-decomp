#include "common.h"
#include "m2c_macros.h"

void func_00202DE8(f32, f32);
void func_00207924();
unsigned char func_00207F84(void);
void func_0020B0E4();
void func_0020B114();
int func_00221644();
void func_0026CCC0();
void func_002ABCA0(s32, f32, f32);
void func_002B8354(s32, f32, f32);
void func_002C32F8(u8);
typedef struct { s128 a, b; } Name;
Name func_0035AB88(const char *);
void func_003664E8();
void func_00367974();
int func_0037D348();
void func_0037D820();
s32 func_004DAE90();
extern s32 D_006981A8;
extern s32 D_006A3318;
extern s32 D_006A331C;
extern s128 D_006DFE20;
extern s128 D_006DFEF0;
extern u8 D_006DFF60;

s32 func_004DC708(void *arg0) {
    u8 sp[0x20] __attribute__((aligned(16)));
    f32 temp_f20;
    s32 temp_s0;
    s32 var_v0;
    void **temp_v0;
    void **temp_v0_2;
    void **temp_v0_3;

    if (func_004DAE90(arg0 + 0x340) != 0) {
        func_00367974(D_006981A8);
        var_v0 = 1;
    } else {
        func_003664E8();
        func_00202DE8(1.0f, 0.33f);
        temp_v0 = (void **)func_0037D348();
        temp_s0 = M2C_FIELD(*temp_v0, s32 (**)(void **, s128), 8)(temp_v0, D_006DFEF0);
        *(Name *)sp = func_0035AB88((const char *)&D_006DFF60);
        func_0037D820(temp_s0, sp);
        func_0020B0E4(-1);
        func_0020B114();
        temp_v0_2 = (void **)func_00221644();
        temp_v0_3 = M2C_FIELD(*temp_v0_2, void **(**)(void **, s128), 8)(temp_v0_2, D_006DFE20);
        M2C_FIELD(*temp_v0_3, void (**)(void **, M2C_UNK, M2C_UNK), 8)(temp_v0_3, 0, 0);
        if (func_00207F84() == 0) {
            temp_f20 = 0.083f;
            func_002ABCA0(D_006A3318, 1.0f, temp_f20);
            func_002B8354(D_006A331C, 1.0f, temp_f20);
        } else {
            func_002C32F8(1);
        }
        func_0026CCC0();
        M2C_FIELD(arg0, s32 *, 0x440) = (s32) (M2C_FIELD(arg0, s32 *, 0x440) + 1);
        func_00207924(1);
        var_v0 = 0;
    }
    return var_v0;
}
