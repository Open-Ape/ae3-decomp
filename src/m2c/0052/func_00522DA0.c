#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001032FC();                         /* extern */
void *func_0041B800();                       /* extern */
extern M2C_UNK D_006AFA38;

/* HAND */
void *func_00522DA0(void *arg0) {
    void *temp_v0;

    temp_v0 = func_0041B800(0xC);
    M2C_FIELD(temp_v0, f32 *, 8) = 0.0f;
    M2C_FIELD(temp_v0, s32 *, 4) = M2C_FIELD(arg0, s32 *, 4);
    M2C_FIELD(temp_v0, M2C_UNK **, 0) = &D_006AFA38;
    func_001032FC(0);
    return temp_v0;
}
