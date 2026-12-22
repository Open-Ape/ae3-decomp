#include "common.h"
#include "m2c_macros.h"

void func_00173304(void *, void *);             /* extern */
void **func_0041B800();                      /* extern */

s32 func_00179358(void *arg0) {
    void **temp_v0;

    temp_v0 = func_0041B800(0x6F0);
    func_00173304(temp_v0, arg0);
    M2C_FIELD(arg0, void ***, 0x74) = temp_v0;
    M2C_FIELD(arg0, void ***, 0x70) = temp_v0;
    return M2C_FIELD(*temp_v0, s32 (**)(void **, void *), 0x104)(temp_v0, (u8 *)arg0 + 0x74);
}
