#include "common.h"
#include "m2c_macros.h"

#ifdef VERSION_SCPS_15096
enum { FADE_OFFSET = 0x610 };
#else
enum { FADE_OFFSET = 0x750 };
#endif

void func_0028B4B8(void *arg0, f32 fparg0) {
    M2C_FIELD(arg0, s32 *, FADE_OFFSET) = 0;
    M2C_FIELD(arg0, s8 *, FADE_OFFSET + 8) = 1;
    M2C_FIELD(arg0, f32 *, FADE_OFFSET + 4) = fparg0;
    return;
}
