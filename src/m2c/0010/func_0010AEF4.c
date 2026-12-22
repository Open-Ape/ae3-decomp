#include "common.h"
#include "m2c_macros.h"

void func_0010D3DC();                     /* static */

void func_0010AEF4(void *arg0) {
    void *var_s0;

    var_s0 = arg0;
    func_0010D3DC(arg0 + 0x10);
    M2C_FIELD(var_s0, s32 *, 0) = 0;
    M2C_FIELD(var_s0, u8 *, 4) = 0;
    M2C_FIELD(var_s0, s32 *, 8) = 0;
    return;
}
