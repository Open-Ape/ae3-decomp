#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0026CD6C(f32);
void func_002C119C();
extern void *D_00693A18;

void func_002C211C(void)
{
    M2C_FIELD(D_00693A18, s32 *, 0x1A4) = 0;
    M2C_FIELD(D_00693A18, s16 *, 0x198) = 0;
    func_002C119C(M2C_FIELD(D_00693A18, s32 *, 0x184), D_00693A18 + 0x20);
    func_0026CD6C(0.3f);
}
