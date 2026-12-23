#include "common.h"
#include "m2c_macros.h"

s32 entities_find_0020B130(void *);
M2C_UNK EntityHandle_assign(void *, s32);
s32 EntityHandle_isValid(void *);

void ScreenLauncherEntity_preDraw(void *arg0) {
    void *var_s1;
    void *temp_t5;
    void *var_s0;

    var_s0 = arg0;
    var_s1 = arg0 + 0xF0;
    temp_t5 = M2C_FIELD(arg0, void **, 0x68);
    M2C_FIELD(arg0, u8 *, 0x100) = (u8) M2C_FIELD(arg0, u8 *, 0x110);
    if (temp_t5 != NULL) {
        M2C_FIELD(temp_t5, u8 *, 4) = (u8) M2C_FIELD(temp_t5, u8 *, 5);
        M2C_FIELD(M2C_FIELD(temp_t5, void **, 0), void (**)(void *), 8)(temp_t5);
    }
    if (EntityHandle_isValid(var_s1) == 0) {
        EntityHandle_assign(var_s1, entities_find_0020B130(var_s0 + 0xB0));
    }
}
