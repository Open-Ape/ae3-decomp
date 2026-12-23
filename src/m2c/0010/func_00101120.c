#include "common.h"
#include "m2c_macros.h"

M2C_UNK (***func_00108280())(M2C_UNK, M2C_UNK);
M2C_UNK RemoveIntcHandler(M2C_UNK, s32);
M2C_UNK RemoveDmacHandler(M2C_UNK, s32);
M2C_UNK DisableIntc(M2C_UNK);
M2C_UNK DisableDmac(M2C_UNK);
extern s32 D_0062EBA4;
extern s32 D_0062EBA8;

void func_00101120(void) {
    DisableDmac(3);
    DisableIntc(8);
    RemoveDmacHandler(3, D_0062EBA4);
    RemoveIntcHandler(8, D_0062EBA8);
}
