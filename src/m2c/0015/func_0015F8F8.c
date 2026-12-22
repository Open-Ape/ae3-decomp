#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0015F580();                  /* extern */
M2C_UNK func_0016EEE8();                  /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
M2C_UNK func_0049CF78();                  /* extern */
s32 func_0015FC98();                 /* static */
extern M2C_UNK **D_0063D588;

void func_0015F8F8(M2C_UNK ***arg0) {
    M2C_UNK ***var_s1;
    M2C_UNK ***var_s2;
    M2C_UNK **var_s0;

    var_s2 = &D_0063D588;
    var_s1 = arg0;
    var_s0 = D_0063D588;
    if (var_s0 == NULL) {
        goto block_2;
    }
    func_0015F580(var_s0);
    func_0041A3B0(var_s0);
    D_0063D588 = NULL;
block_2:
    func_0015FC98(var_s1);
    var_s0 = *var_s1;
    if (var_s0 == NULL) {
        goto block_5;
    }
    func_0049CF78((u8 *)var_s0 + 8);
    func_0016EEE8((u8 *)var_s0 + 4);
    func_0016EEE8(var_s0);
    func_0041A3B0(var_s0);
    return;
block_5:
    return;
}
