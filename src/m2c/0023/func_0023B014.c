#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0023AF08(void *, s32);                 /* extern */

void func_0023B014(void *arg0, void *arg1, s32 arg2) {
    s32 var_t3;
    void *var_t5;

    M2C_FIELD(arg0, void **, 0) = arg1;
    var_t5 = arg0 + 8;
    var_t3 = 3;
    do {
        M2C_FIELD(var_t5, s32 *, 4) = 0;
        M2C_FIELD(var_t5, s32 *, 0x10) = 0;
        M2C_FIELD(var_t5, s32 *, 0) = -1;
        var_t3 -= 1;
        M2C_FIELD(var_t5, f32 *, 8) = 1.0f;
        M2C_FIELD(var_t5, s32 *, 0xC) = 7;
        M2C_FIELD(var_t5, s32 *, 0x14) = 0;
        var_t5 += 0x18;
    } while (var_t3 != -1);
    M2C_FIELD(arg0, s32 *, 4) = 1;
    M2C_FIELD(arg0, s32 *, 0x68) = (s32) M2C_FIELD(M2C_FIELD(arg0, void **, 0), s32 *, 0xC4);
    func_0023AF08(arg0, arg2);
}
