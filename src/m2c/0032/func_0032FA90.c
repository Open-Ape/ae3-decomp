#include "common.h"
#include "m2c_macros.h"
void * _Znwj(u32);
void func_0031BD94(void *, f32, f32);
void func_0031C314();
M2C_UNK func_0035179C(M2C_UNK **, s32, s64, f32, void *, s32, s32);
extern void *D_00697CF4;
extern s32 D_00697CF8;
extern M2C_UNK D_006B2818;

void func_0032FA90(void *arg0, f32 fparg0, f32 fparg1) {
    u8 sp[0x10] __attribute__((aligned(16)));
    M2C_UNK **temp_v0;
    M2C_UNK **var_s0;
    f32 var_f20;
    f32 var_f21;
    s32 var_s3;
    void **var_s2;
    void *var_s1;

    var_f21 = fparg1;
    var_f20 = fparg0;
    var_s2 = (void **)(arg0 + 0x3C);
    var_s3 = 1;
    do {
        var_s1 = *var_s2;
        var_s2++;
        if (var_s1 != NULL) {
            func_0031BD94(sp, var_f20, var_f21);
            temp_v0 = _Znwj(0x60);
            var_s0 = temp_v0;
            func_0035179C(temp_v0, M2C_FIELD(M2C_FIELD(var_s1, void **, 0x58), s32 *, 4), M2C_FIELD(var_s1, s64 *, 0x368), M2C_FIELD(M2C_FIELD(D_00697CF4, void **, 0xF0), f32 *, 0x3C), sp, M2C_FIELD(var_s1, s32 *, 0x330), M2C_FIELD(var_s1, s32 *, 0x334));
            *var_s0 = &D_006B2818;
            func_0031C314(D_00697CF8, var_s0);
        }
        var_s3 -= 1;
    } while (var_s3 >= 0);
}
