#include "common.h"
#include "m2c_macros.h"

extern s32 func_00270144();
extern s32 *func_002716BC(void);
extern int func_0036CC3C(char *);
extern void func_0036CC44();
extern s32 func_0036EDAC(s32, void *, void *);
extern void func_0036EDE8();
extern void func_00371388(s32 *);
extern s32 func_003713E0();
extern M2C_UNK D_00649910;
extern M2C_UNK D_006F20E0;
extern M2C_UNK D_006F24B0;

s32 func_00531F18(s32 arg0, s32 arg1) {
    s32 temp_s0;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 var_s3;
    s32 var_t5;
    s32 var_v0;
    void *temp_a1;
    void *var_s2;

    var_t5 = 0;
    temp_a1 = M2C_FIELD(((arg1 * 0x10) + arg0), void **, 0x48);
    var_s2 = temp_a1 + 0x10;
    if (M2C_FIELD(temp_a1, s32 *, 4) == 0x334753) {
        var_t5 = M2C_FIELD(temp_a1, s32 *, 8) != 0;
    }
    if (!(var_t5 & 0xFF)) {
        var_s3 = 0;
        var_s2 = NULL;
    } else {
        var_s3 = M2C_FIELD(temp_a1, s32 *, 0xC);
    }
    var_v0 = 0;
    if (var_s2 != NULL) {
        temp_v0 = func_0036CC3C(var_s2);
        temp_v0_2 = func_0036EDAC(temp_v0, &D_006F20E0, &D_006F24B0);
        func_0036CC44(var_s2, var_s3, temp_v0_2, temp_v0);
        temp_s0 = func_00270144(&D_00649910, temp_v0_2);
        func_00371388(func_002716BC());
        func_003713E0(func_002716BC(), temp_v0_2 + temp_s0);
        func_0036EDE8(temp_v0_2);
        var_v0 = 1;
    }
    return var_v0;
}
