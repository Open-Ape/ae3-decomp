#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_003F7A18();                      /* extern */
M2C_UNK func_003F7BA8();                      /* extern */

void func_003F7E38(void *arg0) {
    s32 temp_s1;

    temp_s1 = M2C_FIELD(arg0, s32 *, 0x22C);
    func_003F7A18(arg0);
    func_003F7BA8(arg0);
    if (M2C_FIELD(arg0, s32 *, 0x22C) != temp_s1) {
        func_003F7A18(arg0);
    }
}
