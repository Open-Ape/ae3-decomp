#include "common.h"
#include "m2c_macros.h"

s32 mgsStage_getAlertState();
M2C_UNK MGSMonicaCamera_update(void *, s32);
extern void *D_00693C84;

void MGSMonicaEntity_update(void) {
    s32 temp_v0;
    void *var_a0;
    void *var_s0;

    temp_v0 = mgsStage_getAlertState();
    var_s0 = D_00693C84;
    if (D_00693C84 != NULL) {
        var_a0 = var_s0;
        do {
            MGSMonicaCamera_update(var_a0, temp_v0);
            var_s0 = M2C_FIELD(var_s0, void **, 0xE0);
            var_a0 = var_s0;
        } while (var_s0 != NULL);
    }
}
