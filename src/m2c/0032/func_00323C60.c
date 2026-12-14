#include "common.h"
#include "m2c_macros.h"
s32 func_00237D5C();
void func_0033C3E0();
extern s32 D_006970F0;

void func_00323C60(void *arg0) {
    M2C_FIELD(M2C_FIELD(arg0, void **, 0), void (**)(void *), 8)(arg0);
    func_0033C3E0(*(s32 *)((M2C_FIELD(arg0, s32 *, 0x10) * 4) + M2C_FIELD(arg0, s32 *, 0xC)));
    func_00237D5C(&D_006970F0);
}
