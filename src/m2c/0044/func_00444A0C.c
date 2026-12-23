#include "common.h"
#include "m2c_macros.h"

void func_0044496C(u8 *self, f32 value);

void func_00444A0C(u8 *self, f32 value) {
#ifdef VERSION_SCPS_15096
    func_0044496C(self - 0x12C, value);
#else
    func_0044496C(self - 8, value);
#endif
}
