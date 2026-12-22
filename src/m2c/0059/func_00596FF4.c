#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00339F08();                      /* extern */

void func_00596FF4(void *arg0) {
    f32 temp_f1;

    temp_f1 = M2C_FIELD(arg0, f32 *, 0xD8);
    M2C_FIELD(arg0, f32 *, 0xD8) = (f32) (temp_f1 + ((M2C_FIELD(arg0, f32 *, 0xDC) - temp_f1) * M2C_FIELD(arg0, f32 *, 0xE0)));
    func_00339F08(arg0 + 0x80);
}
