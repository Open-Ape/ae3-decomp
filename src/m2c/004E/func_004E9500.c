#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0026CD6C(f32);                         /* extern */
M2C_UNK func_0036EE10();                            /* extern */
M2C_UNK func_0041A3B0();                   /* extern */
extern M2C_UNK D_006A5AE8;
extern M2C_UNK D_006AE430;

void func_004E9500(M2C_UNK *arg0) {
    void **temp_t6;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006AE430;
    temp_t6 = M2C_FIELD(arg0, void ***, 0xC);
    if (temp_t6 != NULL) {
        M2C_FIELD(*temp_t6, void (**)(void **), 4)(temp_t6);
    }
    func_0036EE10();
    func_0026CD6C(0.0f);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006A5AE8;
    func_0041A3B0(arg0);
}
