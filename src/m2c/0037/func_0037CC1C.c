#include "common.h"
#include "m2c_macros.h"

void **func_0041B800();                      /* extern */
M2C_UNK func_005E8068();             /* extern */

void func_0037CC1C(void *arg0, s32 arg1) {
    u8 sp[0x10];
    void **temp_v0;

    M2C_FIELD(arg0, s32 *, 0) = arg1;
    temp_v0 = func_0041B800(0xC);
    func_005E8068(temp_v0, sp);
    M2C_FIELD(arg0, void ***, 4) = temp_v0;
}
