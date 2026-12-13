#include "common.h"
#include "m2c_macros.h"

u8 func_00275ED4(void *, s32);
M2C_UNK func_0023CF94(void *);                      /* extern */

void func_00278550(void *arg0) {
    u8 var_v0;
    void *temp_t7;

    if (M2C_FIELD(arg0, u8 *, 8) != 0) {
        var_v0 = 1;
        if (M2C_FIELD(arg0, u8 *, 0x176) != 0) {
            var_v0 = func_00275ED4(arg0, 1);
        }
        if (var_v0 != 0) {
            temp_t7 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x1C), void **, 0xFC);
            if (M2C_FIELD(temp_t7, s32 *, 0x140) != 0) {
                func_0023CF94(temp_t7);
            }
        }
    }
}
