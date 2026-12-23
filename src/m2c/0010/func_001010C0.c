#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00100BEC();
M2C_UNK (***func_00108280())(M2C_UNK, M2C_UNK);
s32 AddIntcHandler(M2C_UNK, M2C_UNK *, M2C_UNK);
s32 AddDmacHandler(M2C_UNK, M2C_UNK *, M2C_UNK);
M2C_UNK EnableIntc(M2C_UNK);
M2C_UNK EnableDmac(M2C_UNK);
extern s32 D_0062EBA4;
extern s32 D_0062EBA8;
extern M2C_UNK func_00100F7C;
extern M2C_UNK func_00100FE4;

void func_001010C0(void) {
    func_00100BEC();
    D_0062EBA4 = AddDmacHandler(3, &func_00100F7C, 0);
    D_0062EBA8 = AddIntcHandler(8, &func_00100FE4, 0);
    EnableDmac(3);
    EnableIntc(8);
}
