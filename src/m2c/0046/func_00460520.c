#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0010A86C(s32);                         /* extern */
M2C_UNK func_0010A9E8(s32, f32);                    /* extern */
M2C_UNK func_0023964C(s32);                         /* extern */

void func_00460520(void *arg0) {
    s32 temp_s1;

    temp_s1 = arg0 + 0x148;
    func_0010A86C(temp_s1);
    func_0023964C(arg0 + 0x134);
    func_0010A9E8(temp_s1, M2C_FIELD(arg0, f32 *, 0x140));
}
