#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00284534();
M2C_UNK func_003B3A90(s32);
M2C_UNK FlushCache(M2C_UNK);
extern s32 D_0064942C;

void func_00253898(void) {
    func_00284534();
    FlushCache(0);
    func_003B3A90(D_0064942C);
}
