#include "common.h"
#include "m2c_macros.h"

void **func_0020B130();                       /* extern */
M2C_UNK func_0035AB88();                 /* extern */
u8 func_00469838(void);
extern s128 D_006BDF60;

u8 func_00469838(void) {
    void **temp_v0;
    void **temp_v0_2;
    s128 sp[2];

    func_0035AB88(sp);
    temp_v0 = func_0020B130(sp);
    if (temp_v0 == NULL) {
        return 0;
    }
    temp_v0_2 = M2C_FIELD(*temp_v0, void **(**)(void **, s128), 8)(temp_v0, D_006BDF60);
    if (temp_v0_2 == NULL) {
        return 0;
    }
    return M2C_FIELD(*temp_v0_2, s32 (**)(void **), 0x28)(temp_v0_2);
}
