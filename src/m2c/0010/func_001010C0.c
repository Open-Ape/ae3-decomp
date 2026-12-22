#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00100BEC();                            /* extern */
M2C_UNK (***func_00108280())(M2C_UNK, M2C_UNK);     /* extern */
s32 func_004357C0(M2C_UNK, M2C_UNK *, M2C_UNK);     /* extern */
s32 func_004357F0(M2C_UNK, M2C_UNK *, M2C_UNK);     /* extern */
M2C_UNK func_00436628(M2C_UNK);                     /* extern */
M2C_UNK func_004366F8(M2C_UNK);                     /* extern */
extern s32 D_0062EBA4;
extern s32 D_0062EBA8;
extern M2C_UNK func_00100F7C;
extern M2C_UNK func_00100FE4;

void func_001010C0(void) {
    func_00100BEC();
    D_0062EBA4 = func_004357F0(3, &func_00100F7C, 0);
    D_0062EBA8 = func_004357C0(8, &func_00100FE4, 0);
    func_004366F8(3);
    func_00436628(8);
}
