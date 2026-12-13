#include "common.h"
#include "m2c_macros.h"

extern f32 D_00635488;
extern M2C_UNK D_0070BC80;

void func_0058D6D0(void *arg0) {
    f32 temp_f1;

    temp_f1 = D_00635488 * 60.0f;
    M2C_FIELD(arg0, f32 *, 0xB4) = temp_f1;
    M2C_FIELD(arg0, f32 *, 0xB8) = temp_f1;
    M2C_FIELD(arg0, M2C_UNK **, 0xC0) = &D_0070BC80;
}
