#include "common.h"
#include "m2c_macros.h"

extern f32 D_00635484;

#ifdef VERSION_SCPS_15096
enum { FADE_OFFSET = 0x610 };
#else
enum { FADE_OFFSET = 0x750 };
#endif

f32 func_0028B4F8(void *arg0) {
    f32 temp_f1;

    temp_f1 = M2C_FIELD(arg0, f32 *, FADE_OFFSET) + (1.00000000f / (D_00635484 * M2C_FIELD(arg0, f32 *, FADE_OFFSET + 4)));
    M2C_FIELD(arg0, f32 *, FADE_OFFSET) = temp_f1;
    if (1.00000000f < temp_f1) {
        M2C_FIELD(arg0, f32 *, FADE_OFFSET) = (f32) 1.00000000f;
        M2C_FIELD(arg0, s8 *, FADE_OFFSET + 8) = 0;
    } else if (temp_f1 < 0.0f) {
        M2C_FIELD(arg0, s8 *, FADE_OFFSET + 8) = 0;
        M2C_FIELD(arg0, f32 *, FADE_OFFSET) = 0.0f;
    }
    return M2C_FIELD(arg0, f32 *, FADE_OFFSET);
}
