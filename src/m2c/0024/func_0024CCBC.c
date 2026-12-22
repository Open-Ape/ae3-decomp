#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_003F7150(s32, s32);                    /* extern */

void func_0024CCBC(void *arg0, f32 fparg0) {
#ifdef VERSION_SCPS_15096
    M2C_FIELD(arg0, f32 *, 0x70) = fparg0;
    if (M2C_FIELD(arg0, s32 *, 8) == 5) {
        func_003F7150(M2C_FIELD(arg0, s32 *, 0x24), (s32) (fparg0 * 100.0f));
#else
    M2C_FIELD(arg0, f32 *, 0x80) = fparg0;
    if (M2C_FIELD(arg0, s32 *, 8) == 9) {
        func_003F7150(M2C_FIELD(arg0, s32 *, 0x30), (s32) (fparg0 * 100.0f));
#endif
    }
}
