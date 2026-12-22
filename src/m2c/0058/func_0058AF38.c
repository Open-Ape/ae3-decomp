#include "common.h"
#include "m2c_macros.h"

f32 func_00331948();                          /* extern */
extern f32 D_00635488;

void func_0058AF38(void *arg0) {
    func_00331948(arg0 + 0x70);
    if (M2C_FIELD(arg0, u8 *, 0x8C) != 0) {
        M2C_FIELD(arg0, f32 *, 0x88) = (f32) (M2C_FIELD(arg0, f32 *, 0x88) + D_00635488);
    } else {
        M2C_FIELD(arg0, f32 *, 0x88) = 0.0f;
    }
}
