#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_003910B0();                   /* extern */
extern M2C_UNK *D_006496F4;

void func_0026CB8C(void) {
    func_003910B0((u8 *)D_006496F4 + 0x2C);
    M2C_FIELD(D_006496F4, s32 *, 8) = 0;
    M2C_FIELD(D_006496F4, s32 *, 0xC) = 0;
}
