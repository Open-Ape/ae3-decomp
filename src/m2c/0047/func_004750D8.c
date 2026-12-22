#include "common.h"
#include "m2c_macros.h"

M2C_UNK *func_0020B130();                     /* extern */
M2C_UNK func_0035AB88();           /* extern */
M2C_UNK func_0037D93C();              /* extern */
extern s128 D_006BF1A0;
extern M2C_UNK D_006BF780;
extern M2C_UNK D_006BF790;

void func_004750D8(void) {
    u8 sp[0x20];
    M2C_UNK *temp_v0;
    s32 temp_v0_2;

    func_0035AB88(sp, &D_006BF780);
    temp_v0 = func_0020B130(sp);
    if (temp_v0 != NULL) {
        temp_v0_2 = M2C_FIELD(*temp_v0, s32 (**)(M2C_UNK *, s128), 8)(temp_v0, D_006BF1A0);
        if (temp_v0_2 != 0) {
            func_0037D93C(temp_v0_2, &D_006BF790);
        }
    }
}
