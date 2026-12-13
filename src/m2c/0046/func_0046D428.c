#include "common.h"
#include "m2c_macros.h"

s32 func_0010B1FC();                                /* extern */
M2C_UNK func_0010B974(M2C_UNK *, M2C_UNK, M2C_UNK *, M2C_UNK *, f32); /* extern */
extern M2C_UNK D_006BEB78;
extern M2C_UNK D_006BEB80;
extern M2C_UNK D_006BEB90;

void func_0046D428(void *arg0) {
    f32 temp_f0;

    if (func_0010B1FC() != 0) {
        temp_f0 = M2C_FIELD(arg0, f32 *, 0x124) + M2C_FIELD(arg0, f32 *, 0x120);
        M2C_FIELD(arg0, f32 *, 0x124) = temp_f0;
        if (M2C_FIELD(arg0, f32 *, 0x128) <= temp_f0) {
            M2C_FIELD(arg0, f32 *, 0x124) = 0.0f;
            func_0010B974(&D_006BEB78, 1, &D_006BEB80, &D_006BEB90, 10.0f);
        }
    }
}
