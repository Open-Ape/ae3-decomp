#include "common.h"
#include "m2c_macros.h"

void **entities_find_0020B130();
M2C_UNK Octaword_fromText();
u8 func_00469838(void *arg0, const char *name);
extern s128 D_006BDF60;

u8 func_00469838(void *arg0, const char *name) {
    void **temp_v0;
    void **temp_v0_2;
    s128 sp[2];

    Octaword_fromText(sp, name);
    temp_v0 = entities_find_0020B130(sp);
    if (temp_v0 == NULL) {
        return 0;
    }
    temp_v0_2 = M2C_FIELD(*temp_v0, void **(**)(void **, s128), 8)(temp_v0, D_006BDF60);
    if (temp_v0_2 == NULL) {
        return 0;
    }
    return M2C_FIELD(*temp_v0_2, s32 (**)(void **), 0x28)(temp_v0_2);
}
