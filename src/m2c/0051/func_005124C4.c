#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00512370();            /* extern */
s32 func_0051257C();                        /* extern */
M2C_UNK func_005123EC();           /* static */

typedef struct { u8 b[64]; } Elem64;

void func_005124C4(void *arg0, u32 arg1) {
    s32 temp_a3;
    s32 temp_t6;
    s32 temp_t7;
    s32 var_s0;
    Elem64 *var_s1;
    Elem64 *e;
    u32 var_s3;
    void *var_s2;

    var_s2 = arg0;
    var_s3 = arg1;
    temp_t6 = M2C_FIELD(arg0, s32 *, 4);
    if ((u32) ((s32) (M2C_FIELD(arg0, s32 *, 0xC) - temp_t6) >> 6) < arg1) {
        var_s0 = M2C_FIELD(arg0, s32 *, 8);
        temp_a3 = var_s0;
        var_s1 = (Elem64 *) func_0051257C(var_s2, var_s3, temp_t6, temp_a3);
        var_s0 -= temp_t6;
        var_s0 = var_s0 >> 6;
        func_005123EC(M2C_FIELD(var_s2, s32 *, 4), M2C_FIELD(var_s2, s32 *, 8), 0);
        temp_t7 = M2C_FIELD(var_s2, s32 *, 4);
        func_00512370(var_s2, temp_t7, (s32) (M2C_FIELD(var_s2, s32 *, 0xC) - temp_t7) >> 6);
        M2C_FIELD(var_s2, Elem64 **, 8) = var_s1 + var_s0;
        M2C_FIELD(var_s2, Elem64 **, 4) = var_s1;
        M2C_FIELD(var_s2, Elem64 **, 0xC) = var_s1 + var_s3;
    }
}
