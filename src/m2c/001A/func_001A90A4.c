#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);      /* extern */
extern f32 D_00635488;

s32 func_001A90A4(void *arg0) {
    f32 temp_f0;

    temp_f0 = M2C_FIELD(arg0, f32 *, 0xC) - D_00635488;
    M2C_FIELD(arg0, f32 *, 0xC) = temp_f0;
    if (temp_f0 < 0.0f) {
        M2C_FIELD(arg0, f32 *, 0x10) = 0.0f;
        M2C_FIELD(arg0, f32 *, 0xC) = 0.0f;
    }
    return 0;
}
