#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0015DF14(void *, M2C_UNK *);           /* extern */
s16 func_00164B08(s32, s128 *, void *);             /* extern */
s16 func_00164CBC(s32, s16);                        /* extern */
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);    /* extern */
extern s32 D_0063D570;

M2C_UNK *func_0016563C(M2C_UNK *arg0, s128 *arg1, M2C_UNK *arg2) {
    u8 sp[0x50];
    s16 temp_t7;
    s16 temp_v0;
    s32 temp_s0;

    temp_s0 = D_0063D570;
    func_0015DF14(sp, arg2);
    temp_v0 = func_00164B08(temp_s0, arg1, sp);
    temp_t7 = func_00164CBC(D_0063D570, temp_v0);
    M2C_FIELD(arg0, s16 *, 0) = temp_v0;
    M2C_FIELD(arg0, s16 *, 2) = temp_t7;
    return arg0;
}
