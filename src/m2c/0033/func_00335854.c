#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00344534(s32, M2C_UNK);

void func_00335854(void *arg0) {
    s32 var_t6;
    void *var_t7;

    func_00344534(M2C_FIELD(arg0, s32 *, 0x6C), 0);
    var_t7 = arg0;
    var_t6 = 2;
    M2C_FIELD(arg0, f32 *, 0x114) = 1.0f;
    do {
        M2C_FIELD(var_t7, s32 *, 0xF8) = 0;
        var_t6 -= 1;
        M2C_FIELD(var_t7, s32 *, 0x104) = 0;
        var_t7 += 4;
    } while (var_t6 >= 0);
    M2C_FIELD(arg0, s32 *, 0x110) = 0;
    M2C_FIELD(arg0, s128 *, 0x190) = 0;
    M2C_FIELD(arg0, s128 *, 0x1A0) = 0;
}
