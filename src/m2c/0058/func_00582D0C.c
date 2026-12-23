#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);
M2C_UNK func_0031C378();
s32 func_00326194(void *, s32, s32, f32);
M2C_UNK func_00343F70();
M2C_UNK func_0034683C();
s32 func_00346A14();
s32 func_00350988();
extern void *D_00697CF8;

s32 func_00582D0C(void *arg0) {
    void *var_s0;

    var_s0 = M2C_FIELD(arg0, void **, 0x20);
    if (func_00346A14(var_s0, func_00350988()) != 0) {
        M2C_FIELD(var_s0, s32 *, 0x414) = 1;
        func_0034683C(var_s0);
    }
    func_0031C378(D_00697CF8);
    func_00343F70(var_s0);
    return func_00326194(var_s0, 0, 1, 0.0f);
}
