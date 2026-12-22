#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0023DD94();               /* extern */
M2C_UNK func_0042BDA0(); /* extern */
s32 func_004C2A1C();               /* extern */
extern M2C_UNK D_0063DD10;
extern M2C_UNK D_006D09B0;

void func_0018A9DC(s32 arg0, s32 arg1) {
    u8 sp[0x40];
    s32 temp_v0;
    void *temp_t7;

    func_0042BDA0(sp, 0x40, &D_006D09B0, arg1);
    temp_v0 = func_004C2A1C(&D_0063DD10, sp);
    temp_t7 = (u8 *)&D_0063DD10 + (temp_v0 * 8);
    if (temp_v0 >= 0) {
        func_0023DD94(arg0, M2C_FIELD(temp_t7, s32 *, 0x1328), M2C_FIELD(temp_t7, s32 *, 0x132C));
    }
}
