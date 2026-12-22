#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0015E008();    /* extern */
s32 func_00164B08();             /* extern */
s16 func_00164CBC();                        /* extern */
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);   /* extern */
extern s32 D_0063D570;

void *func_00165494(void *arg0, s128 *arg1, s128 first, s128 unused, s128 second) {
    s128 sp[5];
    s128 *var_s2;
    s16 temp_t7;
    s32 *var_s3;
    s32 temp_v0;
    s32 var_s0;
    void *var_s1;

    var_s2 = arg1;
    var_s3 = &D_0063D570;
    var_s1 = arg0;
    var_s0 = D_0063D570;
    func_0015E008(sp, first, second);
    temp_v0 = func_00164B08(var_s0, var_s2, sp);
    var_s0 = temp_v0;
    temp_t7 = func_00164CBC(D_0063D570, temp_v0);
    M2C_FIELD(var_s1, s16 *, 0) = (s16) var_s0;
    M2C_FIELD(var_s1, s16 *, 2) = temp_t7;
    return var_s1;
}
