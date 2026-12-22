#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0029AD68();                     /* extern */
M2C_UNK func_0038872C(); /* extern */
M2C_UNK func_0052C958();                      /* extern */
void func_0052C7E4();                     /* static */
extern M2C_UNK D_006F1788;

void func_0052C8B0(void *arg0) {
    func_0029AD68(arg0, 1);
    M2C_FIELD(M2C_FIELD(arg0, void **, 0), void (**)(void *), 0x10)(arg0);
    M2C_FIELD(arg0, s32 *, 0x310) = 0;
    M2C_FIELD(arg0, s32 *, 0x304) = -1;
    M2C_FIELD(arg0, s8 *, 0x300) = 1;
    M2C_FIELD(arg0, s32 *, 0x308) = -1;
    M2C_FIELD(arg0, s32 *, 0x318) = 0;
    func_0052C958(arg0);
    func_0052C7E4(arg0);
    func_0038872C(arg0 + 0x1B0, &D_006F1788);
}
