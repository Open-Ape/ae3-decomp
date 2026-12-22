#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001015D0(s32);                         /* extern */
M2C_UNK func_0036EDE8(s32);                         /* extern */
extern s32 D_0069821C;

void func_0036C7C8(s32 arg0, s32 arg1) {
    if (arg1 == D_0069821C) {
        func_0036EDE8(arg1);
        D_0069821C = 0;
        return;
    }
    func_001015D0(arg1);
}
