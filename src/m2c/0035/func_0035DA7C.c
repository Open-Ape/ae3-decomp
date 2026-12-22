#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0035D970();                            /* extern */
void func_0035E6F0();                               /* static */
extern u8 D_00697D54;
extern s32 D_00697F54;
extern s32 D_00742C4C;

void func_0035DA7C(void) {
    if (D_00697D54 == 0) {
        D_00742C4C = D_00697F54;
        D_00697D54 = 1;
    }
    func_0035E6F0();
    func_0035D970();
}
