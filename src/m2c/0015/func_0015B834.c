#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0015B480();                            /* extern */
M2C_UNK func_0015B664();                            /* extern */
M2C_UNK func_0015B918(M2C_UNK, M2C_UNK, M2C_UNK);   /* extern */
M2C_UNK func_0049A688(M2C_UNK *);                   /* extern */
extern s8 D_0072C7A0;
extern M2C_UNK D_00771798;
extern s32 D_007717A8;

void func_0015B834(void) {
    if (D_0072C7A0 == 0) {
        func_0049A688(&D_00771798);
        D_0072C7A0 = 1;
    }
    D_007717A8 = 0;
    func_0015B918(1, 1, 1);
    func_0015B664();
    func_0015B480();
}
