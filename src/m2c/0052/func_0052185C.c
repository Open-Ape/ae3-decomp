#include "common.h"
#include "m2c_macros.h"

void Octaword_fromText(void *, const char *);
s32 strcmp(const char *, const char *);
extern char D_006EE7E8[];

s32 func_0052185C(void *arg0, void *arg1, s32 arg2) {
    u8 sp[0x20] __attribute__((aligned(16)));
    const char *temp_s0;
    s32 temp_s4;
    s32 temp_t6;
    s32 var_s2;
    s32 var_s3;
    void *var_s1;

    var_s3 = 0;
    var_s2 = 0;
    temp_s4 = M2C_FIELD(arg0, s32 *, 4);
    if (temp_s4 > 0) {
        var_s1 = arg1;
loop_2:
        temp_t6 = var_s3 * 0x10;
        var_s3 += 1;
        temp_s0 = *(const char **)(M2C_FIELD(arg0, u8 **, 0) + temp_t6);
        if ((strcmp(D_006EE7E8, temp_s0) == 0) || (var_s1 += 0x20, Octaword_fromText(sp, temp_s0), var_s2 += 1, M2C_FIELD(var_s1, s128 *, -0x20) = M2C_FIELD(sp, s128 *, 0x0), M2C_FIELD(var_s1, s128 *, -0x10) = M2C_FIELD(sp, s128 *, 0x10), ((var_s2 < arg2) != 0))) {
            if (var_s3 < temp_s4) {
                goto loop_2;
            }
        }
    }
    return var_s2;
}
