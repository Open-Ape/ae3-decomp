#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00351358();                  /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
extern M2C_UNK D_006B1BC0;

void func_00583710(M2C_UNK **arg0) {
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x2C), s8 *, 0xC8) = 1;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B1BC0;
    M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 0x2C), void **, 4), s8 *, 0x850) = 0;
    func_00351358(arg0);
    func_0041A3B0(arg0);
}
