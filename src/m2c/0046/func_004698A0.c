#include "common.h"
#include "m2c_macros.h"

void **func_0020B130();                       /* extern */
M2C_UNK func_0035AB88();                 /* extern */
extern s128 D_006BDF60;

void func_004698A0(void) {
    void **temp_v0;
    void **temp_v0_2;
    s128 sp[2];

    func_0035AB88(sp);
    temp_v0 = func_0020B130(sp);
    if (temp_v0 != NULL) {
        temp_v0_2 = M2C_FIELD(*temp_v0, void **(**)(void **, s128), 8)(temp_v0, D_006BDF60);
        if (temp_v0_2 != NULL) {
            M2C_FIELD(*temp_v0_2, void (**)(void **, s32), 0x24)(temp_v0_2, 0);
        }
    }
}
