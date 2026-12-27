#include "common.h"
#include "m2c_macros.h"

s128 mgsPlayer_getPosition(void);
M2C_UNK MGSMonicaCamera_lookForPlayer(void *, s128);
extern void *D_00693C84;

void MGSMonicaEntity_interact(void) {
    s128 temp_v0;
    void *var_a0;
    void *var_s0;

    temp_v0 = mgsPlayer_getPosition();
    var_s0 = D_00693C84;
    if (D_00693C84 != NULL) {
        var_a0 = var_s0;
        do {
            MGSMonicaCamera_lookForPlayer(var_a0, temp_v0);
            var_s0 = M2C_FIELD(var_s0, void **, 0xE0);
            var_a0 = var_s0;
        } while (var_s0 != NULL);
    }
}
