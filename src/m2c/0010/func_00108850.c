#include "common.h"
#include "m2c_macros.h"
int func_00221644();
void func_00441F40();
extern s128 D_006B99D0;

s128 func_00108850(void) {
    u8 sp[0x40];
    void **temp_v0;

    func_00441F40(sp);
    temp_v0 = (void **)func_00221644();
    M2C_FIELD(*temp_v0, M2C_UNK (**)(void **, s128, void *), 0xC)(temp_v0, D_006B99D0, sp);
    return (*(s128 *)(sp + 48));
}
